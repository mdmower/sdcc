# SDCC with fixes for mcs51

This is a fork of [SDCC](https://sourceforge.net/projects/sdcc/). Branch `main` is SDCC's trunk
plus commits that fix problems in the mcs51 port and in the code that mcs51 has in common with
other ports. Most of the problems are open tickets in SDCC's trackers.

The findings on each ticket are in [sdcc-triage](https://github.com/mdmower/sdcc-triage), a report
for SDCC's maintainers. The report has the commits of this fork as patches for trunk.

The fixes were written with an AI coding assistant (Claude), which the owner of this repository
directed. SDCC's maintainers have not reviewed them.

## Releases

The [Releases](https://github.com/mdmower/sdcc/releases) page has archives of the compiler for
Linux x86-64 and Windows x86-64.

Versions like `4.6.5-r17322-94-g5fdabcb37` are described by:

1. Upstream SDCC's version number (`4.6.5`)
2. Upstream trunk revision (`r17322`)
3. Number of commits added after upstream trunk (`94`)
4. Hash of the last commit (`g5fdabcb37`)

`sdcc --version` prints similar information: `4.6.5/mdmower-5fdabcb37 #17322`.

To install a release, extract the archive to any directory and add its `bin` directory to `PATH`.
sdcc searches for headers and libraries relative to its own location. The Linux programs are linked
statically; they do not depend on a distribution's libraries.

The archives support every port. They do not include the manual, which is available at: 
https://sdcc.sourceforge.net/doc/sdccman.pdf. The pic14 and pic16 ports need gputils, as they do
with upstream SDCC's releases.

## Commits

Commit subjects start with the tracker and the ticket number, such as `[bugs #3903]`. Commits
marked `[local #NNNN]` fix problems that do not have a ticket.

## Branches and tags

`main` is the only branch. It is a linear series on top of trunk with one commit for each fix, so
that each commit is a patch for trunk.

`main` is rebased onto trunk each time the fork is synchronized with it. Merging trunk into `main`
would keep the commit hashes, but the fixes would then not be a series of patches for the current
trunk. A rebase gives every commit a new hash, so `main` is force pushed after each
synchronization. Between synchronizations, new fixes are added at the head and pushed as
fast-forwards.

To update a clone after a synchronization, run `git fetch` and `git reset --hard origin/main`. Keep
your own commits on another branch, because the reset discards them.

The tags `archive/rNNNNN` are permanent. Each one is the head of `main` before a synchronization,
where rNNNNN is the trunk revision that this head was based on. Use these tags in links that have
to stay valid.

Each release has a tag with the release's name. These tags are permanent too, so the source of a
release stays available after `main` is rebased.

## Building

Build and install the compiler as [doc/README.txt](doc/README.txt) and
[doc/INSTALL.txt](doc/INSTALL.txt) describe.
