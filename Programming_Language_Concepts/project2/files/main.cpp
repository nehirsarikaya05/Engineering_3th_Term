#include <iostream>
#include "Parser.h"

int main(int argc, char** argv) {
    std::string path = "input.txt";
    if (argc > 1) {
        path = argv[1];
    }

    LoadResult data;
    try {
        data = load_file(path);
    } catch (const std::exception& e) {
        std::cerr << "Fatal: " << e.what() << "\n";
        return 1;
    }

    std::cout << "=== OBJECT-ORIENTED RULE EVALUATION ENGINE ===\n";

    if (!data.warnings.empty()) {
        std::cout << "--- LOAD WARNINGS ---\n";
        for (const std::string& w : data.warnings) {
            std::cout << " [WARN] " << w << "\n";
        }
    }

    std::cout << "Loaded " << data.rules.size() << " Rules:\n";
    for (const auto& r : data.rules) {
        std::cout << " - " << r->name() << " : " << r->expr_string() << "\n";
    }

    std::cout << "--- EVALUATING RECORDS ---\n";
    int passed = 0;
    int failed = 0;
    int errors = 0;

    for (const Record& rec : data.records) {
        std::cout << "[RECORD " << rec.id << "]\n";
        for (const auto& r : data.rules) {
            RuleResult res = r->check(rec.ctx); // dynamic dispatch burada
            std::cout << " " << r->name() << " -> ";

            if (res.status == RuleResult::RULE_TRUE) {
                passed++;
                std::cout << "TRUE";
            } else if (res.status == RuleResult::RULE_FALSE) {
                failed++;
                std::cout << "FALSE";
            } else {
                errors++;
                std::cout << "ERROR: " << res.error;
            }

            if (res.has_computed && res.status != RuleResult::RULE_ERROR) {
                std::cout << " (Computed: " << std::fixed << std::setprecision(2) << res.computed << ")";
            }
            std::cout << "\n";
        }
    }

    std::cout << "=== SUMMARY ===\n";
    std::cout << "Records Evaluated : " << data.records.size() << "\n";
    std::cout << "Total Rule Checks : " << (passed + failed + errors)
              << " (Passed: " << passed << ", Failed: " << failed << ", Errors: " << errors << ")\n";
    return 0;
}
