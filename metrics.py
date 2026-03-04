from __future__ import annotations

from dataclasses import dataclass
from typing import Iterable, List, Set
import importlib

from tree_sitter import Language, Parser, Node
import tree_sitter_cpp
import tree_sitter_python

from cpp_cleaner import clean_cpp_code


CPP_LANGUAGE = Language(tree_sitter_cpp.language())
PY_LANGUAGE = Language(tree_sitter_python.language())


def create_parser(isPython: bool) -> Parser:
    if isPython:
        return Parser(PY_LANGUAGE)
    return Parser(CPP_LANGUAGE)


@dataclass(slots=True)
class CodeMetrics:
    # Статистические метрики
    total_var_name_length: int
    source_char_count: int
    sloc: int
    unique_identifiers: int
    comment_ratio: float

    # Синтаксические метрики
    keyword_goto_count: int
    max_line_length: int
    avg_identifier_length: float
    nesting_depth: int

    # Структурные метрики
    cyclomatic_complexity: int
    branch_count: int
    loop_count: int


def walk(node: Node) -> Iterable[Node]:
    yield node
    for child in node.children:
        yield from walk(child)


def metric_identifiers(root: Node) -> tuple[int, int, float]:

    identifiers: List[str] = [
        n.text.decode("utf-8")
        for n in walk(root)
        if n.type == "identifier"
    ]

    total_length: int = sum(len(i) for i in identifiers)
    unique_count: int = len(set(identifiers))
    avg_length: float = total_length / len(identifiers) if identifiers else 0.0

    return total_length, unique_count, avg_length


def remove_ranges_from_code(ranges: list, code: str) -> str:
    """ Удаляет из кода диапазоны """
    if not ranges:
        return code

    ranges.sort()

    merged = []
    cur_start, cur_end = ranges[0]

    for start, end in ranges[1:]:
        if start <= cur_end:
            cur_end = max(cur_end, end)
        else:
            merged.append((cur_start, cur_end))
            cur_start, cur_end = start, end

    merged.append((cur_start, cur_end))

    new_code = []
    last = 0

    for start, end in merged:
        new_code.append(code[last:start])
        last = end

    new_code.append(code[last:])

    return "".join(new_code)


def remove_comments(root: Node, code: str, isPython: bool) -> (str, int):
    """
    Возвращает:
        - новый код без комментариев
        - суммарную длину комментариев
    """
    ranges = []

    for node in walk(root):
        if node.type == "comment":
            ranges.append((node.start_byte, node.end_byte))

        elif isPython:
            if node.type != "expression_statement":
                continue

            named_children = [ch for ch in node.children if ch.is_named]

            if len(named_children) == 1 and named_children[0].type == "string":
                ranges.append(
                    (node.start_byte, node.end_byte)
                )

    new_code = remove_ranges_from_code(ranges, code)

    return new_code, len(code) - len(new_code)


def metric_comments_and_sloc(root: Node, code: str, isPython: bool) -> tuple[int, int, float]:

    code, comments_length = remove_comments(root, code, isPython)

    sloc: int = sum(1 for line in code.splitlines() if line.strip())
    source_chars: int = sum(1 for ch in code if ch not in {' ', '\t', '\n', '\r'})

    comment_ratio: float = comments_length / len(code)

    return sloc, source_chars, comment_ratio


def metric_syntax(root: Node, code: str, isPython: bool) -> tuple[int, int]:

    goto_count: int = 0 if isPython else sum(1 for n in walk(root) if n.type == "goto_statement")
    max_line_length: int = max((len(l) for l in code.splitlines()), default=0)

    return goto_count, max_line_length


def metric_nesting_depth(root: Node, isPython: bool) -> int:

    if isPython:
        BLOCK_NODES: Set[str] = {
            "if_statement",
            "for_statement",
            "while_statement",
            "try_statement",
            "with_statement",
            "function_definition",
            "class_definition",
            "match_statement",
        }
    else:
        BLOCK_NODES: Set[str] = {"compound_statement"}

    def _depth(node: Node, current: int) -> int:
        if node.type in BLOCK_NODES:
            current += 1

        max_depth: int = current

        for child in node.children:
            max_depth = max(max_depth, _depth(child, current))

        return max_depth

    return _depth(root, 0)


def metric_complexity(root: Node, isPython: bool) -> tuple[int, int, int]:

    decisions: int = 0
    branches: int = 0
    loops: int = 0

    if isPython:
        DECISION_NODES: Set[str] = {
            "if_statement",
            "elif_clause",
            "else_clause",
            "for_statement",
            "while_statement",
            "except_clause",
            "conditional_expression",
        }
        BRANCH_NODES: Set[str] = {
            "if_statement",
            "elif_clause",
            "else_clause",
            "except_clause",
        }
        LOOP_NODES: Set[str] = {
            "for_statement",
            "while_statement",
        }
    else:
        DECISION_NODES: Set[str] = {
            "if_statement",
            "for_statement",
            "while_statement",
            "do_statement",
            "case_statement",
            "conditional_expression",
            "catch_clause",
        }
        BRANCH_NODES: Set[str] = {
            "if_statement",
            "case_statement",
            "catch_clause",
        }
        LOOP_NODES: Set[str] = {
            "for_statement",
            "while_statement",
            "do_statement",
        }

    for n in walk(root):
        if n.type in DECISION_NODES:
            decisions += 1
        if n.type in BRANCH_NODES:
            branches += 1
        if n.type in LOOP_NODES:
            loops += 1

    complexity: int = 1 + decisions

    return complexity, branches, loops


def analyze_code(code: str, lang: str) -> CodeMetrics:

    isPython = (lang == "py")

    code = clean_cpp_code(code)

    parser: Parser = create_parser(isPython)
    tree = parser.parse(code.encode("utf-8"))
    root: Node = tree.root_node

    total_len, unique_ids, avg_len = metric_identifiers(root)
    sloc, source_chars, comment_ratio = metric_comments_and_sloc(root, code, isPython)
    goto_count, max_line_len = metric_syntax(root, code, isPython)
    nesting = metric_nesting_depth(root, isPython)
    complexity, branches, loops = metric_complexity(root, isPython)

    return CodeMetrics(
        total_var_name_length=total_len,
        source_char_count=source_chars,
        sloc=sloc,
        unique_identifiers=unique_ids,
        comment_ratio=comment_ratio,
        keyword_goto_count=goto_count,
        max_line_length=max_line_len,
        avg_identifier_length=avg_len,
        nesting_depth=nesting,
        cyclomatic_complexity=complexity,
        branch_count=branches,
        loop_count=loops,
    )