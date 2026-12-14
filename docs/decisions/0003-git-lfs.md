# 0003: binary assets in Git LFS

**Status:** accepted, December 2026.

## Context

Unreal assets (`.uasset`, `.umap`) and art sources (FBX, sounds, textures) are heavy and binary. In plain Git, every version accumulates in the history forever.

## Decision

- Binary types are tracked by **Git LFS** (list in `.gitattributes`).
- `.uasset` and `.umap` are marked `lockable`: lock a map before working on it for a long time (`git lfs lock`).
- Images in `docs/` stay out of LFS so they remain visible directly on GitHub.

## Consequences

- Install Git LFS on each machine: `git lfs install` (once).
- GitHub's free LFS storage is limited (around 1 GB of storage and bandwidth per month at the time of the decision). Watch the usage in the GitHub settings; plan a data pack or another host when the content grows.
