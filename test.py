import time
import json
from pathlib import Path
from metrics import analyze_code

def run_tests():

    tests_folder = Path("tests")

    results_folder = Path("results")
    results_folder.mkdir(exist_ok=True)

    for file_path in tests_folder.iterdir():

        with open(file_path, 'r', encoding='utf-8') as f:
            code = f.read()


        start_time = time.time()

        metrics = analyze_code(code, file_path.suffix[1:])

        result = {
            "file": file_path.name,
            "metrics": {
                "total_var_name_length": metrics.total_var_name_length,
                "source_char_count": metrics.source_char_count,
                "sloc": metrics.sloc,
                "unique_identifiers": metrics.unique_identifiers,
                "comment_ratio": metrics.comment_ratio,
                "keyword_goto_count": metrics.keyword_goto_count,
                "max_line_length": metrics.max_line_length,
                "avg_identifier_length": metrics.avg_identifier_length,
                "nesting_depth": metrics.nesting_depth,
                "cyclomatic_complexity": metrics.cyclomatic_complexity,
                "branch_count": metrics.branch_count,
                "loop_count": metrics.loop_count
            }
        }

        end_time = time.time()
        print(f"Время анализа {file_path.name} : {(end_time - start_time)*1000:.0f} мс")

        json_file = results_folder / f"{file_path.stem + "_" + file_path.suffix[1:]}.json"
        with open(json_file, 'w', encoding='utf-8') as f:
            json.dump(result, f, indent=2, ensure_ascii=False)


if __name__ == "__main__":
    run_tests()