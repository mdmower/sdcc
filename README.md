# SDCC Fork with mcs51 Fixes

This repository forks [SDCC](https://sourceforge.net/projects/sdcc/). The `main` branch tracks
upstream trunk and adds fixes for the mcs51 port, along with fixes in shared compiler code used by
mcs51 and other ports. Most of these fixes correspond to open tickets in SDCC's trackers.

Per-ticket findings and the fork's commits, provided as patches against trunk, live in the
[sdcc-triage](https://github.com/mdmower/sdcc-triage) report for SDCC's maintainers.

The fixes were produced using Claude, an AI coding assistant, under the repository owner's
direction; SDCC's maintainers have not reviewed them.

## Releases

Prebuilt compiler archives for Linux x86-64 and Windows x86-64 are available on the
[Releases](https://github.com/mdmower/sdcc/releases) page.

Release names such as `4.6.5-r17322-94-g5fdabcb37` encode four fields:

1. Upstream SDCC version (`4.6.5`)
2. Upstream trunk revision (`r17322`)
3. Number of fork commits on top of trunk (`94`)
4. Hash of the tip commit (`g5fdabcb37`)

Running `sdcc --version` reports the version, commit hash, and trunk revision as
`4.6.5/mdmower-5fdabcb37 #17322`.

To install a release, unpack the archive anywhere and add its `bin` directory to `PATH`; `sdcc`
looks up headers and libraries relative to its own location. The Linux binaries are statically
linked and do not depend on distribution libraries.

The archives include every SDCC port. They omit the manual, which is available at
https://sdcc.sourceforge.net/doc/sdccman.pdf. As with upstream SDCC releases, the pic14 and pic16
ports require gputils.

## Commits

Commit subjects begin with the tracker name and ticket number, such as `[bugs #3903]`. Commits
prefixed with `[local #NNNN]` fix issues that have no ticket.

## Branches and tags

The repository has a single branch, `main`: a linear series of commits on top of trunk, with one
commit per fix so that each commit serves as a patch against trunk.

Whenever the fork syncs with upstream trunk, `main` is rebased onto the new trunk revision rather
than merged. Merging trunk into `main` would preserve existing commit hashes, but the fixes would
no longer form a patch series against current trunk. Rebasing assigns every commit a new hash, so
`main` is force-pushed after each sync. Between syncs, new fixes are added to the tip of `main` and
pushed as fast-forwards.

To update a local clone after a sync, run `git fetch` followed by `git reset --hard origin/main`.
Keep your own commits on a separate branch so the reset does not discard them.

Two sets of permanent tags preserve history across rebases:

- `archive/rNNNNN` tags mark the tip of `main` right before a sync, where `rNNNNN` is the trunk
  revision that tip was based on. Use these tags for links that need to remain valid.
- Release tags match each release name and keep every release's source available after `main` is
  rebased.

## Building

Follow [doc/README.txt](doc/README.txt) and [doc/INSTALL.txt](doc/INSTALL.txt) to build and install
the compiler from source.
