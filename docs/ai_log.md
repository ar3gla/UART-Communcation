# AI Usage Log

This log documents all AI usage throughout the 5-Step Embedded Systems Workflow.

Students are responsible for ensuring AI use complies with the policy for each step.

---

# Step 1 – Requirements & Constraints

AI Policy:
- AI may be used for verification and clarification of requirements and constraints only.
- AI may NOT generate unverified requirements.
- Students must review and validate all AI output.

For each prompt you did please provide the following information:
### Your Prompt:

### AI Response:

### your Decision:
---

### AI Log – Step 1



---

# Step 2 – System Design & Module Planning

AI Policy:
- AI may be used to verify design comparisons and discuss tradeoffs.
- AI may suggest architectural ideas, but students must produce and justify the final design decisions.
- AI may NOT replace independent engineering reasoning.

---

### AI Log – Step 2



---

# Step 3 – Module Implementation & Testing

AI Policy:
- AI is NOT allowed to generate production code.
- Students must write their own code.
- AI may only be used for debugging assistance and verification of completed work.
- All AI-assisted debugging must be verified through module testing.

---

### AI Log – Step 3



---

# Step 4 – Feature Implementation & System Integration

AI Policy:
- AI is NOT allowed to generate feature implementation or integration code.
- AI may only assist with debugging, verification, and reasoning refinement.
- At least one rejected AI suggestion must be documented.
- All AI-assisted changes must be validated with system-level testing.

---

### AI Log – Step 4



---

# Step 5 – Final Demonstration & Submission

AI Policy:
- AI may not write the report for you.
- AI may only assist in improving clarity and organization after students provide original content.
- AI may not generate unverified technical claims.
- Students remain responsible for accuracy and completeness.

---

### AI Log – Step 5

---


### Your Prompt:
"Here is our project report. Can you check the writing for clarity and fix any awkward sentences without changing any of the technical stuff or adding claims we didn't write ourselves?"

### AI Response:
AI flagged a few run-on sentences in the Introduction and Conclusion and suggested cleaner ways to phrase them. It also pointed out two bullet points in the Technical Achievements section that were basically saying the same thing and suggested merging them.

### Your Decision:
We took the sentence fixes since they made things easier to read without changing the meaning. We left the two bullets separate though — they're actually talking about different things (interrupt-driven I/O vs hardware PWM) so merging them would've lost that distinction.

---

### Your Prompt:
"Can you check if our module descriptions in Section 4.2 match up with what's actually in the code comments and file headers?"

### AI Response:
AI said everything looked consistent but caught that we described `Modes_MCU2.c` as only handling Mode 2 and Mode 3 in the table, when the file header also mentions the idle waiting state as part of what it does.

### Your Decision:
We accepted that one — it was a legitimate oversight on our part so we updated the table to include the waiting state.

---

### Your Prompt:
"Look at our CER sections and tell us if the reasoning actually connects back to the claims or if anything feels like a stretch."

### AI Response:
AI said CER-01 and CER-02 were solid but thought CER-03's reasoning didn't fully explain how checking the SW1 flag at the top of every loop iteration is what prevents missed exits. Said the link between the evidence and the robustness claim could be tighter and suggested a sentence to add.

### Your Decision:
We agreed the gap was real but rewrote that part ourselves instead of just pasting in what AI gave us, since the suggested wording didn't really match how we write.


---
