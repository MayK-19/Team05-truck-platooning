# Project board setup (one-time, about 10 minutes)

The backlog table, the sprint board and the roadmap are a **GitHub Project**. A Project cannot be created by the repository workflows, so one team member creates it once:

1. Repository → **Projects** → **New project** → **Table** → name it `Truck Platooning - Backlog`.
2. **Add items:** click `+` at the bottom → *Add item from repository* → select all issues. (Run the "Bootstrap backlog" workflow first, see below.)
3. **Fields** (Settings of the project → *+ New field*):
   - `Sprint` → type **Iteration**, length 2 weeks
   - `Priority` → single select: High, Medium, Low
   - `Reviewer` → text
   - `Phase` → single select: 1 … 9
   - `Status` → already exists: rename the options to **To do, In progress, Review, Done**
4. **Views** (tabs at the top):

   | View | Layout | Group by | Filter |
   |---|---|---|---|
   | Backlog | Table | Phase | - |
   | Sprint board | Board | Status | current sprint |
   | By member | Table | Assignees | - |
   | Roadmap | Roadmap | Phase | - |

5. **Workflows** (Settings → Workflows): turn on *Item closed → Done*, *Pull request merged → Done*, *Item added to project → To do*.
6. Repository → **Settings → Collaborators**: make sure all five members have *Write* access, and that the project is visible to the professor (Project → Settings → *Manage access*).

## First-time order

1. Merge the pull request that contains this folder into `main`.
2. **Actions → Bootstrap backlog → Run workflow.** It creates the labels, the 9 phase milestones and all issues, assigned to the owners. (Tick *dry run* first to see what it would do.)
3. Create the Project as above.
4. Everyone: read [CONTRIBUTING.md](../../CONTRIBUTING.md), set your git name and email, take your first issue.
5. Protect `main`: Settings → Branches → *Add rule* for `main`: require a pull request with 1 approval, require the CI checks, block force pushes.
