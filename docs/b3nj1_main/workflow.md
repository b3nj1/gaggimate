# b3nj1_main: purpose and workflow

This doc is for any agent or human picking up work in this repo, on any
branch. If you're not currently on `b3nj1_main`, you can still read this
without switching:

```
git show b3nj1_main:docs/b3nj1_main/workflow.md
```

## Why this branch exists

Upstream is `jniebuhr/gaggimate` (remote `origin`). We don't currently
have merge/push rights there. We do have full admin on our own fork,
`b3nj1/gaggimate` (remote `fork`).

We want a maintained personal build that (a) stays close to upstream's
stable releases rather than nightly, and (b) can include fixes and
features we've built or vetted ourselves, on our own timeline —
independent of whether or when any given change also lands upstream via
a PR. `b3nj1_main` is structured so that any change built for it can
equally be proposed upstream, without assuming either outcome up front.

**`b3nj1_main` is public** — the OTA updater (`lib/OTA/src/GitHubOTA.cpp`)
fetches release assets with an unauthenticated HTTPS request, which only
works against a public repo. So `b3nj1/gaggimate`, and every branch
pushed to it including this one, is publicly readable. That's expected
and fine. The one thing to still keep separate: don't include
`docs/b3nj1_main/` in anything pushed to `origin` or proposed as an
upstream PR — it's our own process notes, not upstream's concern, not a
secrecy requirement.

## What b3nj1_main is

- Created from the upstream `v1.8.1` tag (not `master`, not `nightly` —
  those are less vetted).
- A long-running branch that only moves forward via:
  1. **Merges of upstream stable tags** as jniebuhr cuts new stable
     releases (`git merge vX.Y.Z`, not rebase — this branch is a shared
     reference point, don't rewrite its history).
  2. **Merges of our own vetted feature/fix branches** (see below).
- No direct commits to `b3nj1_main` other than those two kinds of merges.
  If something needs writing directly (like this doc), it goes in on its
  own commit, clearly separable, ideally still via a short branch + merge.

## Feature/fix branch conventions

Every change we want in `b3nj1_main` starts as its own branch, written so
it can serve **either** as an upstream PR **or** as a merge/cherry-pick
target into `b3nj1_main` — we decide which (or both) after it's built and
tested, not before.

To keep both doors open:

1. **Branch off the relevant upstream ref**, not off `b3nj1_main` — e.g.
   off `origin/master` or the stable tag the fix targets — so the diff is
   directly PR-able against upstream without our fork-only history mixed
   in. (`fix/gm-839-puck-flow-estimator-latch`, already in progress on
   this repo, follows this pattern.)
2. **One concern per branch.** Don't bundle unrelated fixes, unrelated CI
   changes, or drive-by cleanups into a feature branch — it keeps the
   diff reviewable and PR-able as-is.
3. **Match upstream code style exactly** (indentation, formatting) so the
   branch could be opened as a PR as-is. Don't let editor
   auto-formatting drift the indent width in files you touch.
4. **Fork-only infrastructure changes** (things upstream would have no
   reason to want, e.g. CI tweaks specific to running on our fork) go in
   their own clearly-labeled branch, never mixed into a feature branch.
   These merge into `b3nj1_main` but are not upstream PR candidates.
5. **Self-contained commit messages** — write them as if they're going
   upstream (no "for b3nj1_main" references), since they might.
6. **Tests where the existing test envs support it.** Upstream already
   has `native_autotune` and `native_puckflow` native test envs in
   `platformio.ini` for exactly this kind of host-side testing — use that
   pattern rather than skipping tests.
7. When a branch is ready and tested: merge it into `b3nj1_main`, and
   separately/optionally open it as a PR upstream from the same branch.

## Where these docs live

Committed under `docs/b3nj1_main/` on the `b3nj1_main` branch itself:

- `docs/b3nj1_main/workflow.md` — this file.
- `docs/b3nj1_main/briefs/` — one file per feature/fix effort, written
  before the branch work starts, capturing what we found and what we
  intend to build.

Rationale for this location over anything branch-independent (repo docs,
a wiki, memory-only): feature/fix branches are meant to be based on
upstream refs (see convention #1), so they won't have this directory in
their working tree. That's fine — it's a short `git show b3nj1_main:...`
away, and keeps upstream-facing branches free of our fork-only process
docs (which would look out of place in a PR diff). `b3nj1_main` itself
always has the full history since these docs are among its first commits
after the `v1.8.1` base.
