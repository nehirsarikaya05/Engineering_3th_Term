#include <iostream>
#include "Parser.h"

static std::string fmt2(double v) {
    std::ostringstream os;
    os << std::fixed << std::setprecision(2) << v;
    return os.str();
}

int main(int argc, char** argv) {
    std::string path = argc > 1 ? argv[1] : "input.txt";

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
        for (const auto& w : data.warnings) std::cout << " [WARN] " << w << "\n";
    }
    std::cout << "Loaded " << data.rules.size() << " Rules:\n";
    for (const auto& r : data.rules)
        std::cout << " - " << r->name() << " : " << r->expr_string() << "\n";

    std::cout << "--- EVALUATING RECORDS ---\n";
    int passed = 0, failed = 0, errors = 0;
    for (const Record& rec : data.records) {
        std::cout << "[RECORD " << rec.id << "]\n";
        for (const auto& r : data.rules) {
            RuleResult res = r->check(rec.ctx);          // dynamic dispatch burada
            std::cout << " " << r->name() << " -> ";
            switch (res.status) {
                case RuleResult::RULE_TRUE:  ++passed; std::cout << "TRUE";  break;
                case RuleResult::RULE_FALSE: ++failed; std::cout << "FALSE"; break;
                case RuleResult::RULE_ERROR: ++errors; std::cout << "ERROR: " << res.error; break;
            }
            if (res.has_computed && res.status != RuleResult::RULE_ERROR)
                std::cout << " (Computed: " << fmt2(res.computed) << ")";
            std::cout << "\n";
        }
    }

    std::cout << "=== SUMMARY ===\n";
    std::cout << "Records Evaluated : " << data.records.size() << "\n";
    std::cout << "Total Rule Checks : " << (passed + failed + errors)
              << " (Passed: " << passed << ", Failed: " << failed << ", Errors: " << errors << ")\n";
    return 0;
}
