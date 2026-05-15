| Evidence | Description | Result |
|----------|-------------|--------|
| Call graph | MCU1 and MCU2 function call hierarchy showing init chain, state handlers, mode logic, and ISRs | — |
| Data flow diagram | Full data path from PC terminals through UART handlers, ring buffers, mode logic, and MCU-to-MCU UART link | — |
| CER-01 | Mode 1 terminal output — user selects `w` → "White LED is on.", enters `100` → "White LED is displayed at 100% brightness." | PASS |
| CER-02 | Mode 2 dual Tera Term windows — MCU1 cycles Red→Green via SW2, sends to MCU2 via SW1, MCU2 receives and takes its turn | PASS |
| CER-03 | Mode 3 chat — MCU1 sends "hello", MCU2 replies "i got ur message", exchange continues, ends with "bye" | PASS |
| ROB-01 | Mode 1 invalid input — user types `u` → "Invalid input." printed, menu reappears, no crash | PASS |
| ROB-02 | Mode 3 SW1 exit mid-chat — both terminals return to menu cleanly, MCU2 shows "Waiting for command from MCU1..." | PASS |
| Mode 1 color test | Cycled c→cyan, p→purple, w→white, b→blue — correct confirmation printed each time | PASS |
| Mode 1 PWM test | Entered duty 0, 50, 100 — "Blue LED displayed at 0%, 50%, 100% brightness" printed correctly | PASS |
| Demo video | Full end-to-end walkthrough of all three modes — [youtube.com/shorts/08GFVUot0Q4](https://youtube.com/shorts/08GFVUot0Q4?feature=share) | PASS |
