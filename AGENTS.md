# YUTI OS engineering handoff

## Shared stopping point for all four developers

Harsh has set the final scope for this round to the verified desktop,
visual and presentation polish, and a portfolio-ready v0.1 QEMU kit.
Read [the shared checkpoint](checkpoints/LATEST.md) after fetching.
This supersedes the continuous backlog for this round. Preserve work
already in flight. Leave additional systems work for a new request.

The last developer integrating changes must verify the combined build,
record its exact tested revision and limitations, push directly, compare
the remote SHA, report the result and stop all their agents. Once marked
complete, do not start another milestone or make another routine handoff
commit. If a concurrent change lands, recheck the changed code before
claiming the combined build passed.

## Recovery and verification

Read MASTER_PLAN.md (the original directive), especially §§3–12, 39, 42–43
and 47–51, and follow its recovery protocol on every session. Harsh leads
the project. Use one integration writer. Work only on Harsh02709/YutiOS,
branch `finals`. Preserve main, existing edits and shared history. No PRs,
forks, per-session branches, resets or force pushes.

1. Inspect origin, status, branch, available tools and authentication. Fetch
   `git fetch origin refs/heads/finals:refs/remotes/origin/finals`.
   Switch to finals and fast-forward only after preserving local work.
2. Read the state, task, roadmap, matrix, bugs, results, changelog, docs
   and checkpoints/LATEST.md listed in §6. Inspect recent commits and
   relevant code. Reproduce the last verified tests before extending it.
3. Keep execution in QEMU. Never target a host disk. Distinguish compiled,
   host-tested, boot-tested and integration-tested features. Record evidence.
4. Inspect staged files and fetch before each direct push. Checkpoint at
   meaningful milestones and approximately every 10–15 minutes when practical.
   Commit tested implementation first, then record its actual hash in the
   checkpoint. Push to finals and compare git ls-remote origin refs/heads/finals
   with local HEAD. Follow §§9 and 49 if interrupted or remote access fails.
