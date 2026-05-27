# Git Commands for Bug Fixes and RTC Timezone Enhancement

## Step 1: Check Current Status

```bash
cd /Users/nhantran/Desktop/MGBA/mgba
git status
```

## Step 2: Stage All Changes

```bash
# Stage modified files
git add src/arm/arm.c
git add src/util/vfs/vfs-fd.c
git add src/util/vfs/vfs-mem.c
git add src/gba/memory.c

# Stage new files
git add src/core/rtc-timezone.c
git add include/mgba/core/rtc-timezone.h
git add BUG_REPORT_AND_FIXES.md
git add RTC_TIMEZONE_GUIDE.md

# Or stage all at once
git add -A
```

## Step 3: Commit Changes

```bash
git commit -m "Fix critical bugs and add RTC timezone support

Critical Bug Fixes:
- Fix NULL pointer dereference in ARMHotplugAttach/Detach
- Fix file descriptor leak in VFileFromFD
- Fix integer overflow in VFS seek operations
- Fix memory leak in GBAMemoryInit

New Feature:
- Add timezone-aware RTC support with automatic system timezone detection
- Support for named timezones and manual offset configuration
- Cross-platform support (Windows, Linux, macOS, BSD)
- Configuration file integration

Files Modified:
- src/arm/arm.c
- src/util/vfs/vfs-fd.c
- src/util/vfs/vfs-mem.c
- src/gba/memory.c

Files Added:
- src/core/rtc-timezone.c
- include/mgba/core/rtc-timezone.h
- BUG_REPORT_AND_FIXES.md
- RTC_TIMEZONE_GUIDE.md"
```

## Step 4: Create a New Branch (Recommended)

```bash
# Create and switch to a new branch
git checkout -b bugfix/critical-fixes-and-rtc-timezone

# Or if you want separate branches:
# git checkout -b bugfix/critical-null-pointer-fixes
# git checkout -b feature/rtc-timezone-support
```

## Step 5: Push to Remote

```bash
# Push to your fork or the main repository
git push origin bugfix/critical-fixes-and-rtc-timezone

# If this is the first push of this branch
git push -u origin bugfix/critical-fixes-and-rtc-timezone
```

## Step 6: Create Pull Request

### Option A: Using GitHub CLI (if installed)

```bash
gh pr create --title "Fix critical bugs and add RTC timezone support" \
  --body-file PULL_REQUEST_TEMPLATE.md \
  --base master \
  --head bugfix/critical-fixes-and-rtc-timezone
```

### Option B: Using GitHub Web Interface

1. Go to: https://github.com/mgba-emu/mgba
2. Click "Pull requests" tab
3. Click "New pull request"
4. Select your branch: `bugfix/critical-fixes-and-rtc-timezone`
5. Fill in the template below

---

## Alternative: If You Want to Push to Current Branch

```bash
# Check current branch
git branch

# Stage and commit
git add -A
git commit -m "Fix critical bugs and add RTC timezone support"

# Push to current branch
git push origin HEAD
```

---

## Troubleshooting

### If you get "Permission denied"
You may need to fork the repository first and push to your fork:

```bash
# Add your fork as a remote
git remote add myfork https://github.com/YOUR_USERNAME/mgba.git

# Push to your fork
git push myfork bugfix/critical-fixes-and-rtc-timezone
```

### If you need to amend the commit
```bash
# Make additional changes
git add <files>
git commit --amend --no-edit

# Force push (only if you haven't shared the branch yet)
git push -f origin bugfix/critical-fixes-and-rtc-timezone
```

### If you want to split into multiple commits
```bash
# Reset the last commit but keep changes
git reset --soft HEAD~1

# Stage and commit separately
git add src/arm/arm.c src/util/vfs/vfs-fd.c src/util/vfs/vfs-mem.c src/gba/memory.c
git commit -m "Fix critical bugs: NULL pointer, file descriptor leak, integer overflow, memory leak"

git add src/core/rtc-timezone.c include/mgba/core/rtc-timezone.h RTC_TIMEZONE_GUIDE.md
git commit -m "Add timezone-aware RTC support"

git add BUG_REPORT_AND_FIXES.md
git commit -m "Add comprehensive bug report and documentation"