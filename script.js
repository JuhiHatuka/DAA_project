console.log("script loaded");

async function analyzePlagiarism() {

    const text1 = document.getElementById("doc1").value.trim();
    const text2 = document.getElementById("doc2").value.trim();

    if (!text1 || !text2) {
        alert("Please enter text in both documents before analyzing.");
        return;
    }

    const resultDiv = document.getElementById("result");
    const verdictEl = document.getElementById("verdict");

    // Show result area and set loading state
    resultDiv.style.display = "block";
    verdictEl.innerText = "Analyzing...";

    // Reset scores
    document.getElementById("lcs-score").innerText = "...";
    document.getElementById("word-score").innerText = "...";
    document.getElementById("kmp-score").innerText = "...";
    document.getElementById("rk-score").innerText = "...";
    document.getElementById("percentage").innerText = "...";
    document.getElementById("progress-bar").style.width = "0%";
    document.getElementById("matches").innerHTML = "";

    try {

        let response = await fetch(
            "/analyze",
            {
                method: "POST",
                headers: {
                    "Content-Type": "application/json"
                },
                body: JSON.stringify({
                    doc1: text1,
                    doc2: text2
                })
            }
        );

        if (!response.ok) {
            const errData = await response.json();
            throw new Error(errData.error || `Server error: ${response.status}`);
        }

        let data = await response.json();

        let lcs  = data.lcs  ?? 0;
        let word = data.word ?? 0;
        let kmp  = data.kmp  ?? 0;
        let rk   = data.rk   ?? 0;

        document.getElementById("lcs-score").innerText  = lcs.toFixed(2)  + "%";
        document.getElementById("word-score").innerText = word.toFixed(2) + "%";
        document.getElementById("kmp-score").innerText  = kmp.toFixed(2)  + "%";
        document.getElementById("rk-score").innerText   = rk.toFixed(2)   + "%";

        let overall = (lcs * 0.4) + (word * 0.3) + (kmp * 0.2) + (rk * 0.1);

        document.getElementById("progress-bar").style.width = overall + "%";
        document.getElementById("percentage").innerText = overall.toFixed(2) + "%";

        // Match progress bar color to verdict
        const bar = document.getElementById("progress-bar");
        if (overall >= 70) {
            bar.style.background = "linear-gradient(to right, #ef4444, #dc2626)";
        } else if (overall >= 40) {
            bar.style.background = "linear-gradient(to right, #f59e0b, #d97706)";
        } else {
            bar.style.background = "linear-gradient(to right, #22c55e, #16a34a)";
        }

        let verdict = "";
        if (overall >= 70)       verdict = "HIGH Plagiarism Detected";
        else if (overall >= 40)  verdict = "MODERATE Similarity — Review Recommended";
        else                     verdict = "LOW Similarity — Likely Original";

        verdictEl.innerText = verdict;

        document.getElementById("matches").innerHTML =
            "<pre>" + (data.report || "") + "</pre>";

    } catch (error) {

        console.error(error);
        verdictEl.innerText = "Error: " + error.message;
    }
}