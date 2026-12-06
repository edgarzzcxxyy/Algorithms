# 系统稳定性 (Life System Stability)

A single-file web app that treats life as a system of four subsystems (学业 / 金钱 / 人际 / 身心), scores how stable each one is, and checks whether they can back each other up when something goes wrong.

Open `index.html` in a browser (data stays in that browser), or use the published Claude artifact (data syncs between phone and laptop).

## What it measures
- **学业**: GPA against your own lines (stable 3.7 / acceptable 3.6 / watch 3.3), expected grade per course (A- and up ideal, B+ fine, B is the floor, B- and below unstable), and a difficulty budget (difficulty × credits ÷ 4).
- **金钱**: months of runway, monthly net flow, debt, number of credit cards/lines.
- **人际**: how many kinds of circles your close people come from, how concentrated they are in one circle, how many people you could ask for help.
- **身心**: weekly 1–10 self-ratings for sleep, energy, mood, body.

## How the pieces fit
- **Overall** = 55% average + 30% weakest subsystem + 15% redundancy.
- **Backup (冗余)**: for each subsystem, how much the others can catch it, from an editable 0–3 support matrix and each helper's own surplus above 40.
- **因素**: anything with upside and risk (a credit card, a hard course). Check order: does the system stay above 60 → what is the benefit → do you need it now.
- **压力测试**: apply a shock and run four rounds: subsystems below 60 drag their dependents down, strong ones absorb part of the drag and pull the hurt one back.
- **记录**: snapshots over time, with an early warning when one subsystem drops twice in a row.
