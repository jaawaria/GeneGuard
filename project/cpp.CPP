#include <algorithm>
#include <cctype>
#include <iostream>
#include <limits>
#include <memory>
#include <string>
#include <vector>

// ============================================================================
// Base Class: Mutation (Abstract)
// Demonstrates encapsulation, inheritance interface, and polymorphism.
// ============================================================================
class Mutation {
protected:
    std::string geneName_;
    std::string referenceSequence_;
    std::string patientSequence_;

public:
    Mutation(std::string geneName, std::string referenceSequence, std::string patientSequence)
        : geneName_(std::move(geneName)),
          referenceSequence_(std::move(referenceSequence)),
          patientSequence_(std::move(patientSequence)) {}

    virtual ~Mutation() = default;

    // Pure virtual methods overridden by derived mutation types (Polymorphism)
    virtual std::string getMutationCategory() const = 0;
    virtual int calculateRiskScore() const = 0;
    virtual std::string getClinicalAssessment() const = 0;

    // Controlled read access (Encapsulation)
    const std::string& getGeneName() const { return geneName_; }
    const std::string& getReferenceSequence() const { return referenceSequence_; }
    const std::string& getPatientSequence() const { return patientSequence_; }

    virtual void displayReport(std::ostream& out) const {
        out << "  Gene Name           : " << geneName_ << "\n"
            << "  Mutation Category   : " << getMutationCategory() << "\n"
            << "  Reference Sequence  : " << referenceSequence_ << "\n"
            << "  Patient Sequence    : " << patientSequence_ << "\n"
            << "  Estimated Risk Score: " << calculateRiskScore() << "%\n"
            << "  Clinical Assessment : " << getClinicalAssessment() << "\n";
    }
};

// ============================================================================
// Derived Class: MissenseMutation
// ============================================================================
class MissenseMutation : public Mutation {
public:
    using Mutation::Mutation;

    std::string getMutationCategory() const override {
        return "Missense Mutation (Single-Nucleotide Substitution)";
    }

    int calculateRiskScore() const override {
        return 50;
    }

    std::string getClinicalAssessment() const override {
        if (geneName_ == "HBB") {
            return "Moderate risk (50%): Single-base substitution in HBB may be associated with "
                   "sickle cell trait or hemoglobin variant; recommend clinical correlation and genetic counseling.";
        }
        return "Moderate risk (50%): Single-base substitution alters a codon and may moderately affect "
               "protein structure or function.";
    }
};

// ============================================================================
// Derived Class: NonsenseMutation
// ============================================================================
class NonsenseMutation : public Mutation {
public:
    using Mutation::Mutation;

    std::string getMutationCategory() const override {
        return "Nonsense Mutation (Premature Termination Codon)";
    }

    int calculateRiskScore() const override {
        return 85;
    }

    std::string getClinicalAssessment() const override {
        if (geneName_ == "BRCA1") {
            return "High risk (85%): Premature stop codon in BRCA1 may yield a truncated protein and "
                   "increase hereditary breast and ovarian cancer susceptibility; consult a genetic specialist.";
        }
        return "High risk (85%): Introduces a premature stop codon (TAA, TAG, or TGA), leading to "
               "protein truncation and likely loss of normal function.";
    }
};

// ============================================================================
// Derived Class: FrameshiftMutation
// ============================================================================
class FrameshiftMutation : public Mutation {
public:
    using Mutation::Mutation;

    std::string getMutationCategory() const override {
        return "Frameshift Mutation (Insertion / Deletion)";
    }

    int calculateRiskScore() const override {
        return 95;
    }

    std::string getClinicalAssessment() const override {
        if (geneName_ == "CFTR") {
            return "Critical risk (95%): Sequence length discrepancy in CFTR indicates an insertion or "
                   "deletion shifting the reading frame, strongly associated with cystic fibrosis risk.";
        }
        return "Critical risk (95%): Insertion or deletion shifts the downstream reading frame, "
               "typically causing severe alteration of the encoded protein.";
    }
};

// ============================================================================
// Utility & Classification Helpers
// ============================================================================
namespace SequenceUtils {

std::string toUpperCase(std::string input) {
    std::transform(input.begin(), input.end(), input.begin(), [](unsigned char ch) {
        return static_cast<char>(std::toupper(ch));
    });
    return input;
}

bool isValidDnaSequence(const std::string& seq) {
    if (seq.empty()) {
        return false;
    }
    return std::all_of(seq.begin(), seq.end(), [](unsigned char ch) {
        return ch == 'A' || ch == 'T' || ch == 'C' || ch == 'G';
    });
}

bool containsStopCodon(const std::string& seq) {
    return seq.find("TAA") != std::string::npos ||
           seq.find("TAG") != std::string::npos ||
           seq.find("TGA") != std::string::npos;
}

} // namespace SequenceUtils

// ============================================================================
// Analyzer Service Class
// ============================================================================
class MutationAnalyzer {
private:
    std::vector<std::unique_ptr<Mutation>> analyzedReports_;

public:
    // Returns true if a mutation was detected and recorded; false if sequence matches reference.
    bool analyzeAndRecord(const std::string& geneName,
                          const std::string& rawReferenceSeq,
                          const std::string& rawPatientSeq) {
        const std::string normalizedGene = SequenceUtils::toUpperCase(geneName);
        const std::string refSeq = SequenceUtils::toUpperCase(rawReferenceSeq);
        const std::string patSeq = SequenceUtils::toUpperCase(rawPatientSeq);

        if (refSeq == patSeq) {
            return false;
        }

        std::unique_ptr<Mutation> mutationObj;

        if (patSeq.size() != refSeq.size()) {
            mutationObj = std::make_unique<FrameshiftMutation>(normalizedGene, refSeq, patSeq);
        } else if (SequenceUtils::containsStopCodon(patSeq)) {
            mutationObj = std::make_unique<NonsenseMutation>(normalizedGene, refSeq, patSeq);
        } else {
            mutationObj = std::make_unique<MissenseMutation>(normalizedGene, refSeq, patSeq);
        }

        analyzedReports_.push_back(std::move(mutationObj));
        return true;
    }

    const Mutation* getLatestReport() const {
        if (analyzedReports_.empty()) {
            return nullptr;
        }
        return analyzedReports_.back().get();
    }

    bool hasReports() const {
        return !analyzedReports_.empty();
    }

    void printAllReports(std::ostream& out) const {
        if (analyzedReports_.empty()) {
            out << "\nNo mutation records available.\n";
            return;
        }

        out << "\n============================================================\n"
            << "            SAVED MUTATION ANALYSIS REPORTS (" << analyzedReports_.size() << ")\n"
            << "============================================================\n";

        for (std::size_t i = 0; i < analyzedReports_.size(); ++i) {
            out << "\n[Record #" << (i + 1) << "]\n";
            analyzedReports_[i]->displayReport(out);
            out << "------------------------------------------------------------\n";
        }
    }
};

// ============================================================================
// Console Application Layer
// ============================================================================
class AnalyzerApplication {
private:
    MutationAnalyzer analyzer_;

    static void clearInputStream() {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

    static std::string promptValidDna(const std::string& label) {
        std::string seq;
        while (true) {
            std::cout << label;
            std::cin >> seq;
            seq = SequenceUtils::toUpperCase(seq);
            if (SequenceUtils::isValidDnaSequence(seq)) {
                return seq;
            }
            std::cout << "Invalid DNA sequence. Use only A, T, C, and G characters.\n";
        }
    }

    void handleAnalyzePatient() {
        std::string patientName;
        std::string geneName;

        clearInputStream();
        std::cout << "\nEnter patient name: ";
        std::getline(std::cin, patientName);

        std::cout << "Enter target gene symbol (e.g., HBB, BRCA1, CFTR): ";
        std::cin >> geneName;

        const std::string refDna = promptValidDna("Enter reference DNA sequence (A/T/C/G): ");
        const std::string patDna = promptValidDna("Enter patient DNA sequence   (A/T/C/G): ");

        if (!analyzer_.analyzeAndRecord(geneName, refDna, patDna)) {
            std::cout << "\nResult for " << patientName
                      << ": No sequence variation detected. DNA matches the reference sequence.\n";
            return;
        }

        const Mutation* latest = analyzer_.getLatestReport();
        std::cout << "\n============================================================\n"
                  << "            DIAGNOSTIC SCREENING REPORT\n"
                  << "============================================================\n"
                  << "  Patient Name        : " << patientName << "\n";
        if (latest != nullptr) {
            latest->displayReport(std::cout);
        }
        std::cout << "============================================================\n";
    }

public:
    void run() {
        int choice = 0;

        while (true) {
            std::cout << "\n============================================================\n"
                      << "       GENETIC DISEASE & MUTATION ANALYZER (OOP)\n"
                      << "============================================================\n"
                      << "  1. Analyze Patient DNA Sequence\n"
                      << "  2. View All Saved Reports\n"
                      << "  3. Exit\n"
                      << "------------------------------------------------------------\n"
                      << "Enter your choice (1-3): ";

            if (!(std::cin >> choice)) {
                std::cout << "Invalid input. Please enter a number between 1 and 3.\n";
                clearInputStream();
                continue;
            }

            switch (choice) {
                case 1:
                    handleAnalyzePatient();
                    break;
                case 2:
                    analyzer_.printAllReports(std::cout);
                    break;
                case 3:
                    std::cout << "\nExiting application. Goodbye.\n";
                    return;
                default:
                    std::cout << "Invalid option. Please select 1, 2, or 3.\n";
                    break;
            }
        }
    }
};

int main() {
    AnalyzerApplication app;
    app.run();
    return 0;
}