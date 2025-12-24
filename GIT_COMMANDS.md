# ?? Quick GitHub Commands Reference

Essential git commands for working with this project.

---

## ?? First Time Setup

```bash
# Clone the repository
git clone https://github.com/YOUR_USERNAME/egyptian-artifact-viewer.git
cd egyptian-artifact-viewer

# Configure git (if not done)
git config --global user.name "Your Name"
git config --global user.email "your.email@example.com"

# View current configuration
git config --list
```

---

## ?? Daily Workflow

```bash
# Check status
git status

# Pull latest changes
git pull origin main

# Create new branch for feature
git checkout -b feature/my-new-feature

# Make changes to files...

# See what changed
git diff

# Add files to staging
git add .                    # Add all changes
git add Source.cpp          # Add specific file
git add *.cpp               # Add all .cpp files

# Commit changes
git commit -m "feat: add my new feature"

# Push to GitHub
git push origin feature/my-new-feature
```

---

## ?? Branch Operations

```bash
# List all branches
git branch -a

# Switch to existing branch
git checkout main
git checkout feature/annotation-visuals

# Create and switch to new branch
git checkout -b feature/new-feature

# Delete local branch
git branch -d feature/old-feature

# Delete remote branch
git push origin --delete feature/old-feature
```

---

## ?? Working with Remotes

```bash
# View remotes
git remote -v

# Add upstream (original repo)
git remote add upstream https://github.com/original/egyptian-artifact-viewer.git

# Fetch from upstream
git fetch upstream

# Merge upstream changes
git checkout main
git merge upstream/main

# Sync fork with upstream
git fetch upstream
git checkout main
git merge upstream/main
git push origin main
```

---

## ?? Commit Best Practices

```bash
# Good commit messages
git commit -m "feat(annotation): add visual markers"
git commit -m "fix(measurement): correct distance calculation"
git commit -m "docs(readme): update installation steps"
git commit -m "refactor(render): optimize draw calls"

# Commit with detailed message
git commit -m "feat(export): add CSV export

- Implement csvExport() function
- Add CSV format option to menu
- Update documentation
- Add error handling"

# Amend last commit (before push)
git commit --amend -m "feat: corrected commit message"

# Stage and commit in one command
git commit -am "fix: quick bug fix"  # Only for tracked files
```

---

## ?? Viewing History

```bash
# View commit history
git log
git log --oneline          # Compact view
git log --graph           # With branch graph
git log -5                # Last 5 commits

# View changes in commit
git show <commit-hash>

# View file history
git log Source.cpp

# Search commits
git log --grep="annotation"
```

---

## ?? Undoing Changes

```bash
# Discard unstaged changes
git checkout -- Source.cpp

# Unstage file (keep changes)
git reset HEAD Source.cpp

# Undo last commit (keep changes)
git reset --soft HEAD~1

# Undo last commit (discard changes) - DANGEROUS!
git reset --hard HEAD~1

# Revert commit (creates new commit)
git revert <commit-hash>

# Discard all local changes - DANGEROUS!
git reset --hard HEAD
```

---

## ?? Inspecting Changes

```bash
# Show changes not staged
git diff

# Show changes staged
git diff --staged

# Compare branches
git diff main..feature/my-branch

# Show files changed
git diff --name-only

# Show statistics
git diff --stat
```

---

## ??? Tags and Releases

```bash
# List tags
git tag

# Create annotated tag
git tag -a v2.5.0 -m "Version 2.5.0 release"

# Push tag to remote
git push origin v2.5.0

# Push all tags
git push origin --tags

# Delete tag
git tag -d v2.5.0
git push origin --delete v2.5.0
```

---

## ?? Debugging

```bash
# Find which commit broke something
git bisect start
git bisect bad                  # Current version is bad
git bisect good v2.0.0         # v2.0.0 was good
# Git checks out commits, you test each:
git bisect good                # If this commit works
git bisect bad                 # If this commit broken
git bisect reset               # When done

# Find who changed a line
git blame Source.cpp

# Show file at specific commit
git show <commit>:Source.cpp
```

---

## ?? Cleanup

```bash
# Remove untracked files - CAREFUL!
git clean -n                   # Dry run (preview)
git clean -f                   # Force remove
git clean -fd                  # Remove directories too

# Prune deleted remote branches
git remote prune origin

# Garbage collection
git gc
```

---

## ?? Merging and Rebasing

```bash
# Merge feature branch into main
git checkout main
git merge feature/my-feature

# Rebase feature branch onto main
git checkout feature/my-feature
git rebase main

# Interactive rebase (squash commits)
git rebase -i HEAD~3           # Last 3 commits

# Abort merge/rebase
git merge --abort
git rebase --abort
```

---

## ?? Emergency Commands

```bash
# Stash changes temporarily
git stash                      # Save changes
git stash list                 # View stashes
git stash pop                  # Restore changes
git stash drop                 # Delete stash

# Save work in progress
git add .
git commit -m "WIP: save progress"

# Recover deleted branch (if recent)
git reflog                     # Find commit hash
git checkout -b recovered-branch <hash>

# Force push (DANGEROUS - overwrites remote)
git push origin main --force
```

---

## ?? GitHub-Specific

```bash
# Clone with HTTPS
git clone https://github.com/username/repo.git

# Clone with SSH (after setup)
git clone git@github.com:username/repo.git

# Change remote URL
git remote set-url origin https://github.com/username/repo.git

# Fork workflow
git remote add upstream https://github.com/original/repo.git
git fetch upstream
git merge upstream/main
```

---

## ?? Common Workflows

### Feature Development
```bash
# 1. Update main
git checkout main
git pull origin main

# 2. Create feature branch
git checkout -b feature/new-feature

# 3. Make changes and commit
git add .
git commit -m "feat: implement new feature"

# 4. Push to GitHub
git push origin feature/new-feature

# 5. Create Pull Request on GitHub

# 6. After merge, cleanup
git checkout main
git pull origin main
git branch -d feature/new-feature
```

### Bug Fix
```bash
# 1. Create hotfix branch
git checkout -b hotfix/bug-description

# 2. Fix bug and commit
git add .
git commit -m "fix: resolve bug description"

# 3. Push and create PR
git push origin hotfix/bug-description
```

### Update Fork
```bash
# 1. Add upstream if not exists
git remote add upstream https://github.com/original/repo.git

# 2. Fetch upstream changes
git fetch upstream

# 3. Merge into main
git checkout main
git merge upstream/main

# 4. Push to your fork
git push origin main
```

---

## ?? SSH Key Setup (One-time)

```bash
# Generate SSH key
ssh-keygen -t ed25519 -C "your.email@example.com"

# Start SSH agent
eval "$(ssh-agent -s)"

# Add key
ssh-add ~/.ssh/id_ed25519

# Copy public key (Windows)
clip < ~/.ssh/id_ed25519.pub

# Add to GitHub: Settings ? SSH Keys ? New SSH Key
```

---

## ?? Tips and Tricks

```bash
# Create alias for common commands
git config --global alias.st status
git config --global alias.co checkout
git config --global alias.br branch
git config --global alias.ci commit

# Now use: git st, git co, git br, git ci

# View pretty log
git config --global alias.lg "log --graph --pretty=format:'%Cred%h%Creset -%C(yellow)%d%Creset %s %Cgreen(%cr) %C(bold blue)<%an>%Creset' --abbrev-commit"

# Use: git lg

# Ignore file locally (don't commit .gitignore change)
git update-index --assume-unchanged Source.cpp

# Undo ignore
git update-index --no-assume-unchanged Source.cpp
```

---

## ?? Learn More

- [Git Documentation](https://git-scm.com/doc)
- [GitHub Guides](https://guides.github.com/)
- [Git Cheat Sheet](https://education.github.com/git-cheat-sheet-education.pdf)
- [Interactive Git Tutorial](https://learngitbranching.js.org/)

---

## ?? Get Help

```bash
# Command help
git help <command>
git help commit
git help merge

# Short help
git <command> -h
git commit -h
```

---

**Print this page for quick reference! ???**
