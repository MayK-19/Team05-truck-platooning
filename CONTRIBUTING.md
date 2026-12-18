# How we work (read this once)

We work in **agile sprints**. Everything is tracked on GitHub, so the professor can see who did what.

| Where | What you find |
|---|---|
| **Projects** tab | The sprint board, the backlog table (grouped by phase) and the roadmap |
| **Issues → Milestones** | Phase 1 to Phase 9 with a progress bar |
| **Pull requests** | Every finished task, with author, reviewer and checks |
| **Actions** | Automatic checks (build, tests, docs links) |
| **Insights → Contributors** | Commits per member on `main` |

## The 6 steps for every task

1. **Pick** an issue assigned to you (Projects → board, filter by your name). Move the card to *In progress*.
2. **Branch** from an up-to-date `main`:
   ```bash
   git checkout main && git pull
   git checkout -b prasad/21-wcet-measurement      # <your first name>/<issue number>-<short-title>
   ```
3. **Commit** small steps with your own name. Start the message with the issue number:
   ```
   #21 Measure WCET of the follower step
   ```
4. **Push** and open a **pull request** to `main`. Write `Closes #21` in it. Fill in the template.
5. **Review:** the reviewer named in the issue checks it and approves or asks for changes. The card moves to *Review* automatically.
6. **Merge** with **"Create a merge commit"** (never squash, so every commit stays visible). Nobody merges their own pull request. The issue closes and the card moves to *Done*. Delete the branch.

## Rules

- **Never push to `main` directly.** Only pull requests.
- **One branch per task**, 1 to 5 days. No long-lived personal branches.
- **Your own work under your own name.** Set it once:
  ```bash
  git config --global user.name  "Your Name"
  git config --global user.email "the email of your GitHub account"
  ```
  Check on GitHub (Settings → Emails) that this email is yours, or your commits will not show under your name.
- **Reviewer is another person**, never yourself. Reviewing is also work and counts.
- **Small pull requests** (under about 300 changed lines) are reviewed faster.
- **Status stays true.** If something is not done, the issue stays open. If the design changes, update the docs in the same pull request.
- A draw.io diagram change needs the `.drawio` file **and** the exported `.svg`.

## Definition of Done (every task)

- [ ] Every "done when" point in the issue is met
- [ ] Pull request reviewed by the named reviewer and merged
- [ ] CI checks are green
- [ ] Docs, README or requirements status updated if affected

## Sprints

2 weeks each. Planning on the first day (each member takes issues from the backlog), a 15-minute check-in twice a week, review and retrospective on the last day. Notes go to `docs/agile/sprint-<n>.md`. Details: [docs/agile/working-agreement.md](docs/agile/working-agreement.md).
