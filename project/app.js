/* =====================================================================
   PART 1: CORE LOGIC
   A line-by-line port of your C++ classes. The rules are identical:
   - same sequence -> no mutation
   - different length -> Frameshift (95%)
   - same length + contains TAA/TAG/TGA -> Nonsense (85%)
   - otherwise -> Missense (50%)
   Do not edit this part unless you also change your C++ code.
   ===================================================================== */

class Mutation {                                   // abstract base class
  constructor(geneName, referenceSequence, patientSequence) {
    this.geneName = geneName;
    this.referenceSequence = referenceSequence;
    this.patientSequence = patientSequence;
  }
  getMutationCategory() { throw new Error("Not implemented"); }
  calculateRiskScore() { throw new Error("Not implemented"); }
  getClinicalAssessment() { throw new Error("Not implemented"); }
}

class MissenseMutation extends Mutation {
  getMutationCategory() { return "Missense Mutation (Single-Nucleotide Substitution)"; }
  calculateRiskScore() { return 50; }
  getClinicalAssessment() {
    if (this.geneName === "HBB") {
      return "Moderate risk (50%): Single-base substitution in HBB may be associated with sickle cell trait or hemoglobin variant; recommend clinical correlation and genetic counseling.";
    }
    return "Moderate risk (50%): Single-base substitution alters a codon and may moderately affect protein structure or function.";
  }
}

class NonsenseMutation extends Mutation {
  getMutationCategory() { return "Nonsense Mutation (Premature Termination Codon)"; }
  calculateRiskScore() { return 85; }
  getClinicalAssessment() {
    if (this.geneName === "BRCA1") {
      return "High risk (85%): Premature stop codon in BRCA1 may yield a truncated protein and increase hereditary breast and ovarian cancer susceptibility; consult a genetic specialist.";
    }
    return "High risk (85%): Introduces a premature stop codon (TAA, TAG, or TGA), leading to protein truncation and likely loss of normal function.";
  }
}

class FrameshiftMutation extends Mutation {
  getMutationCategory() { return "Frameshift Mutation (Insertion / Deletion)"; }
  calculateRiskScore() { return 95; }
  getClinicalAssessment() {
    if (this.geneName === "CFTR") {
      return "Critical risk (95%): Sequence length discrepancy in CFTR indicates an insertion or deletion shifting the reading frame, strongly associated with cystic fibrosis risk.";
    }
    return "Critical risk (95%): Insertion or deletion shifts the downstream reading frame, typically causing severe alteration of the encoded protein.";
  }
}

const SequenceUtils = {
  toUpperCase: (s) => s.toUpperCase(),
  isValidDnaSequence: (s) => s.length > 0 && /^[ATCG]+$/.test(s),
  containsStopCodon: (s) => s.includes("TAA") || s.includes("TAG") || s.includes("TGA"),
};

class MutationAnalyzer {
  constructor() { this.analyzedReports = []; }

  // Returns the new Mutation, or null if the sequence matches the reference.
  analyzeAndRecord(patientName, geneName, rawRef, rawPat) {
    const gene = SequenceUtils.toUpperCase(geneName);
    const ref = SequenceUtils.toUpperCase(rawRef);
    const pat = SequenceUtils.toUpperCase(rawPat);

    if (ref === pat) return null;

    let mutation;
    if (pat.length !== ref.length) mutation = new FrameshiftMutation(gene, ref, pat);
    else if (SequenceUtils.containsStopCodon(pat)) mutation = new NonsenseMutation(gene, ref, pat);
    else mutation = new MissenseMutation(gene, ref, pat);

    mutation.patientName = patientName;            // the C++ app only prints this; we keep it for the saved list
    this.analyzedReports.push(mutation);
    return mutation;
  }

  getLatestReport() { return this.analyzedReports[this.analyzedReports.length - 1] || null; }
  hasReports() { return this.analyzedReports.length > 0; }
  clearReports() { this.analyzedReports = []; }
}

/* =====================================================================
   PART 2: USER INTERFACE
   Connects the form (index.html) to the analyzer above.
   ===================================================================== */

const analyzer = new MutationAnalyzer();
const $ = (id) => document.getElementById(id);

const el = {
  form: $("analyze-form"),
  name: $("patient-name"),
  geneSelect: $("gene-select"),
  geneCustomWrap: $("gene-custom-wrap"),
  geneCustom: $("gene-custom"),
  ref: $("ref-seq"),
  pat: $("pat-seq"),
  resultPanel: $("result-panel"),
  savedList: $("saved-list"),
  savedCount: $("saved-count"),
  clearSaved: $("btn-clear-saved"),
};

function escapeHtml(text) {
  return text.replace(/[&<>"']/g, (c) => ({ "&": "&amp;", "<": "&lt;", ">": "&gt;", '"': "&quot;", "'": "&#39;" }[c]));
}

function showError(inputEl, errId, message) {
  $(errId).textContent = message || "";
  inputEl.classList.toggle("invalid", Boolean(message));
}

// Cleans pasted sequences (removes spaces and line breaks), then uppercases.
const cleanSeq = (s) => SequenceUtils.toUpperCase(s.replace(/\s+/g, ""));

// Draws one sequence row; bases that differ from the other row are highlighted.
function sequenceRow(label, seq, other) {
  const len = Math.max(seq.length, other.length);
  let cells = "";
  for (let i = 0; i < len; i++) {
    const base = seq[i];
    if (base === undefined) { cells += '<span class="gap diff">–</span>'; continue; }
    const diff = other[i] !== base ? " diff" : "";
    cells += `<span class="${base}${diff}">${base}</span>`;
  }
  return `<div class="align-row"><span class="align-name">${label}</span><span class="seq">${cells}</span></div>`;
}

function alignmentHtml(m) {
  return `<div class="align">
      ${sequenceRow("Reference", m.referenceSequence, m.patientSequence)}
      ${sequenceRow("Patient", m.patientSequence, m.referenceSequence)}
    </div>
    <p class="legend">Highlighted positions differ between the two sequences. A dash means the sequence is shorter at that position.</p>`;
}

function reportHtml(m) {
  const risk = m.calculateRiskScore();
  return `<div class="report">
    <h2>Diagnostic screening report</h2>
    <p class="gene-line">Patient: <strong>${escapeHtml(m.patientName)}</strong> &nbsp;|&nbsp; Gene: <strong>${escapeHtml(m.geneName)}</strong></p>
    <div class="risk r${risk}"><span class="risk-num">${risk}%</span><span class="risk-label">estimated risk score</span></div>
    <div class="meter r${risk}"><div style="width:${risk}%"></div></div>
    <p class="category">${escapeHtml(m.getMutationCategory())}</p>
    <p class="assessment">${escapeHtml(m.getClinicalAssessment())}</p>
    ${alignmentHtml(m)}
  </div>`;
}

function renderSaved() {
  const reports = analyzer.analyzedReports;
  el.savedCount.textContent = reports.length;
  el.clearSaved.hidden = !analyzer.hasReports();
  if (!analyzer.hasReports()) {
    el.savedList.innerHTML = '<p class="empty">No mutation records yet. Analyze a patient to create the first one.</p>';
    return;
  }
  el.savedList.innerHTML = reports.map((m, i) => `
    <article class="record">
      <h3>Record #${i + 1}: ${escapeHtml(m.patientName)}</h3>
      <dl>
        <dt>Gene name</dt><dd>${escapeHtml(m.geneName)}</dd>
        <dt>Mutation category</dt><dd>${escapeHtml(m.getMutationCategory())}</dd>
        <dt>Estimated risk score</dt><dd>${m.calculateRiskScore()}%</dd>
        <dt>Clinical assessment</dt><dd>${escapeHtml(m.getClinicalAssessment())}</dd>
      </dl>
      ${alignmentHtml(m)}
    </article>`).reverse().join("");   // newest first
}

function currentGene() {
  return el.geneSelect.value === "OTHER" ? el.geneCustom.value.trim() : el.geneSelect.value;
}

function handleAnalyze(event) {
  event.preventDefault();

  const patientName = el.name.value.trim();
  const gene = currentGene();
  const ref = cleanSeq(el.ref.value);
  const pat = cleanSeq(el.pat.value);

  let valid = true;
  showError(el.name, "err-patient-name", patientName ? "" : "Enter the patient's name.");
  if (!patientName) valid = false;

  if (el.geneSelect.value === "OTHER") {
    showError(el.geneCustom, "err-gene-custom", gene ? "" : "Enter a gene symbol, for example TP53.");
    if (!gene) valid = false;
  }
  const dnaMsg = "Invalid DNA sequence. Use only A, T, C, and G characters.";
  if (!SequenceUtils.isValidDnaSequence(ref)) { showError(el.ref, "err-ref-seq", dnaMsg); valid = false; }
  else showError(el.ref, "err-ref-seq", "");
  if (!SequenceUtils.isValidDnaSequence(pat)) { showError(el.pat, "err-pat-seq", dnaMsg); valid = false; }
  else showError(el.pat, "err-pat-seq", "");
  if (!valid) return;

  const mutation = analyzer.analyzeAndRecord(patientName, gene, ref, pat);

  el.resultPanel.hidden = false;
  if (mutation === null) {
    el.resultPanel.className = "panel no-variation";
    el.resultPanel.innerHTML = `<h2>Result for ${escapeHtml(patientName)}</h2>
      <p>No sequence variation detected. DNA matches the reference sequence.</p>`;
  } else {
    el.resultPanel.className = "panel";
    el.resultPanel.innerHTML = reportHtml(analyzer.getLatestReport());
    renderSaved();
  }
  el.resultPanel.scrollIntoView({ behavior: "smooth", block: "nearest" });
}

el.geneSelect.addEventListener("change", () => {
  el.geneCustomWrap.hidden = el.geneSelect.value !== "OTHER";
  if (!el.geneCustomWrap.hidden) el.geneCustom.focus();
});

$("btn-example").addEventListener("click", () => {
  el.name.value = "Sample Patient";
  el.geneSelect.value = "HBB";
  el.geneCustomWrap.hidden = true;
  el.ref.value = "ATGGTGCACCTGACTCCTGAGGAG";
  el.pat.value = "ATGGTGCACCTGACTCCTGTGGAG";   // one substitution -> missense
});

$("btn-clear").addEventListener("click", () => {
  el.form.reset();
  el.geneCustomWrap.hidden = true;
  [["name", "err-patient-name"], ["geneCustom", "err-gene-custom"], ["ref", "err-ref-seq"], ["pat", "err-pat-seq"]]
    .forEach(([key, errId]) => showError(el[key], errId, ""));
  el.resultPanel.hidden = true;
});

el.clearSaved.addEventListener("click", () => {
  analyzer.clearReports();
  renderSaved();
});

el.form.addEventListener("submit", handleAnalyze);
renderSaved();
