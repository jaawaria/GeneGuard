#include <cctype>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

class DnaSequence {
private:
    std::string bases_;

    static std::string normalize(const std::string& input) {
        std::string result;
        for (unsigned char character : input) {
            if (!std::isspace(character)) {
                result += static_cast<char>(std::toupper(character));
            }
        }
        return result;
    }

public:
    explicit DnaSequence(const std::string& input) : bases_(normalize(input)) {
        if (bases_.empty()) {
            throw std::invalid_argument("Sequence cannot be empty.");
        }

        for (char base : bases_) {
            if (base != 'A' && base != 'C' && base != 'G' && base != 'T') {
                throw std::invalid_argument("Use only A, C, G, and T.");
            }
        }
    }

    const std::string& getBases() const {
        return bases_;
    }

    std::size_t length() const {
        return bases_.length();
    }
};

class Mutation {
protected:
    std::size_t position_;
    char referenceBase_;
    char sampleBase_;

public:
    Mutation(std::size_t position, char referenceBase, char sampleBase)
        : position_(position), referenceBase_(referenceBase), sampleBase_(sampleBase) {}

    virtual ~Mutation() = default;
    virtual void display(std::ostream& output) const = 0;
};

class SubstitutionMutation : public Mutation {
public:
    using Mutation::Mutation;

    void display(std::ostream& output) const override {
        output << "Position " << position_ << ": "
               << referenceBase_ << " -> " << sampleBase_ << '\n';
    }
};

class MutationAnalyzer {
public:
    std::vector<std::unique_ptr<Mutation>> compare(
        const DnaSequence& reference,
        const DnaSequence& sample) const {
        if (reference.length() != sample.length()) {
            throw std::invalid_argument(
                "The reference and sample sequences must have the same length.");
        }

        std::vector<std::unique_ptr<Mutation>> differences;
        for (std::size_t i = 0; i < reference.length(); ++i) {
            if (reference.getBases()[i] != sample.getBases()[i]) {
                differences.push_back(std::make_unique<SubstitutionMutation>(
                    i + 1, reference.getBases()[i], sample.getBases()[i]));
            }
        }
        return differences;
    }
};

class AnalyzerApplication {
private:
    static bool promptText(const std::string& prompt, std::string& value) {
        while (true) {
            std::cout << prompt;
            if (!std::getline(std::cin, value)) {
                return false;
            }
            if (!value.empty()) {
                return true;
            }
            std::cout << "Please enter a value.\n";
        }
    }

    static bool promptSequence(const std::string& prompt, std::string& value) {
        while (true) {
            std::string input;
            std::cout << prompt;
            if (!std::getline(std::cin, input)) {
                return false;
            }

            try {
                value = DnaSequence(input).getBases();
                return true;
            } catch (const std::invalid_argument& error) {
                std::cout << error.what() << '\n';
            }
        }
    }

public:
    void run() const {
        std::cout << "GeneGuard - DNA Sequence Comparator\n"
                  << "Educational use only; this program does not assess disease risk.\n\n";

        std::string gene;
        if (!promptText("Gene symbol (label only, e.g. HBB): ", gene)) {
            return;
        }

        std::string referenceText;
        if (!promptSequence("Reference DNA sequence: ", referenceText)) {
            return;
        }
        const DnaSequence reference(referenceText);

        std::string sampleText;
        while (true) {
            if (!promptSequence("Sample DNA sequence: ", sampleText)) {
                return;
            }
            if (sampleText.length() == reference.length()) {
                break;
            }
            std::cout << "Sequences must have the same length ("
                      << reference.length() << " bases). Please try again.\n";
        }
        const DnaSequence sample(sampleText);

        const MutationAnalyzer analyzer;
        const std::vector<std::unique_ptr<Mutation>> differences =
            analyzer.compare(reference, sample);

        std::cout << "\nComparison for " << gene << ":\n";
        if (differences.empty()) {
            std::cout << "No differences found in the sequences provided.\n";
        } else {
            std::cout << differences.size() << " base difference(s) found:\n";
            for (const auto& difference : differences) {
                difference->display(std::cout);
            }
        }

        std::cout << "\nA sequence difference alone does not show whether it affects health.\n"
                  << "This educational comparison is not a diagnosis or medical advice.\n";
    }
};

int main() {
    const AnalyzerApplication app;
    app.run();
    return 0;
}
