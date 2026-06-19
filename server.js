const express = require("express");
const cors = require("cors");
const fs = require("fs");
const { exec } = require("child_process");
const path = require("path");

const app = express();

app.use(cors());
app.use(express.json({ limit: "5mb" }));

// Serve frontend files (index.html, style.css, script.js)
app.use(express.static(path.join(__dirname)));

// Detect OS and pick the right executable
const EXE = process.platform === "win32" ? ".\\daa_1.exe" : "./daa_1";

app.post("/analyze", (req, res) => {

    const doc1 = (req.body.doc1 || "").trim();
    const doc2 = (req.body.doc2 || "").trim();

    if (!doc1 || !doc2) {
        return res.status(400).json({
            error: "Both documents must have content."
        });
    }

    try {
        fs.writeFileSync("input1.txt", doc1);
        fs.writeFileSync("input2.txt", doc2);
        console.log("Input files written.");
    } catch (err) {
        console.error("Failed to write input files:", err);
        return res.status(500).json({ error: "Failed to write input files." });
    }

    exec(EXE, { timeout: 30000 }, (error, stdout, stderr) => {

        // Log everything for debugging
        console.log("--- stdout ---\n", stdout);
        console.log("--- stderr ---\n", stderr);
        if (error) console.error("--- exec error ---\n", error.message);

        // Even if exit code != 0, try to parse stdout first
        // (C++ returns 1 on empty docs but may still print something)
        if (!stdout || stdout.trim() === "") {
            return res.status(500).json({
                error: error
                    ? `Executable error: ${error.message}${stderr ? " | stderr: " + stderr : ""}`
                    : "No output from executable. Is daa_1.exe in the same folder as server.js?"
            });
        }

        const report = stdout;

        let lcs  = 0;
        let word = 0;
        let kmp  = 0;
        let rk   = 0;

        const lines = report.split("\n");

        for (const line of lines) {
            const m = line.match(/^RESULT_(\w+)=([\d.]+)/);
            if (!m) continue;
            const val = parseFloat(m[2]);
            if (m[1] === "LCS")  lcs  = val;
            if (m[1] === "WORD") word = val;
            if (m[1] === "KMP")  kmp  = val;
            if (m[1] === "RK")   rk   = val;
        }

        res.json({ report, lcs, word, kmp, rk });
    });
});

app.listen(5000, () => {
    console.log(`Server running on port 5000`);
    console.log(`Executable: ${EXE}`);
    console.log(`Make sure daa_1.exe is in: ${__dirname}`);
});