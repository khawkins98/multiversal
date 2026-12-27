# ABI contribution preparation

Status: preparation only, 2026-12-27. No interface definitions or generator
changes have been authored in this branch. No upstream submission is authorized
by this record. This plan is preparatory work assisted by an AI agent, not a
claim of independently certified clean-room development.

## Baselines and ownership

- Multiversal upstream: `0b3806c82e2b5a7347c99f7fdf35de890e285ac4`.
- Retro68 upstream: `195f854709fe44307f64953c79a9d30bebcdc0ac`.
- Forks: https://github.com/khawkins98/multiversal and
  https://github.com/khawkins98/Retro68.
- Interface definitions and generation belong in Multiversal. Retro68 can
  subsequently adopt an exact tested Multiversal submodule revision. Preserve
  both upstream remotes and focused branches. Do not change the Apps compiler
  pin or publish compiler images during this preparation.

## Contribution policy inspection

Checked upstream root listings, README and COPYING files, Retro68 `.github/`,
`docs/`, `docs/ai/`, `.agents/skills/`, GitHub community-profile metadata, and
recent issue/PR bodies for AI contribution statements. Multiversal has no
`.github` directory or root contribution/agent policy in the inspected tree.
Retro68 has no root CONTRIBUTING, AGENTS, AI policy or pull request template in
the inspected tree. Its `.github` contains workflows. The full recursive
Retro68 tree response is truncated inside vendored sources, so root, docs and
agent directories were inspected separately. Recheck all policies before a
future submission, including the actual modified directory.

Retro68's `docs/ai/2026-10-04-atomic-helpers.md` and
`docs/ai/2026-10-04-ehframe-gc-custom-output-sections.md` explicitly label their
content AI-generated. PRs 324 and 325 disclose AI assistance. These are
precedents, not a general permission, approval of this work, or an instruction
to omit disclosure. No explicit project-wide AI contribution policy was found.
Absence of a published rule is not affirmative permission. Do not assert human
authorship of agent output or conceal assistance if later submitting upstream.

Policy/source links:

- https://github.com/autc04/Retro68/blob/195f854709fe44307f64953c79a9d30bebcdc0ac/README.md
- https://github.com/autc04/Retro68/tree/195f854709fe44307f64953c79a9d30bebcdc0ac/docs/ai
- https://github.com/autc04/Retro68/pull/325
- https://github.com/autc04/Retro68/pull/324
- https://github.com/autc04/multiversal/blob/0b3806c82e2b5a7347c99f7fdf35de890e285ac4/README.md
- https://github.com/autc04/multiversal/blob/0b3806c82e2b5a7347c99f7fdf35de890e285ac4/COPYING

Multiversal's README traces its definitions to the clean-room Executor lineage;
its COPYING is the MIT permission notice and must be preserved. Retro68's own
parts are GPL3+, with other licenses and runtime exceptions described in its
README. License each change according to its destination; do not describe the
entire combined toolchain as MIT. Vendored GCC has separate contribution
guidance and is outside this work's scope.

## Provenance boundary before implementation

The agent preparing this plan inherited SheepStation issue 28's account of an
Apple Universal Interfaces 3.4.2 ABI audit, sizes, offsets and proposed return
types, plus local compatibility code. This is prior exposure and cannot honestly
be represented as an unexposed implementation participant. No Apple SDK source
was fetched or read for this preparation. Existing audit conclusions are leads,
not independently established public specifications.

Do not copy or translate Apple SDK declarations, comments, macros, archives or
headers into YAML. Do not generate definitions from proprietary headers. Do not
claim that public availability of a download grants redistribution rights.

Before writing each definition or generator fix, assemble a source ledger with
public Apple documentation URLs, edition/section/page, retrieval date, factual
contract derived in fresh words, and corresponding independent test. Obtain
the return convention from documented ABI rules and target behavior rather
than merely trusting the audit. Retain original public sources and test results
outside the patch when redistribution rights are uncertain. A reviewer must
check source provenance as well as code.

If formal separation is needed, use a genuinely unexposed implementer receiving
only a reviewed factual specification, not this inherited conversation or Apple
headers. A fresh agent prompt alone does not establish legal clean-room
independence. Obtain maintainer agreement on the intended evidence/process
before any future upstream submission; contacting maintainers requires separate
authorization. This plan is an engineering process, not a legal opinion.

## First bounded investigation: TEGetPoint

1. Locate a public documented TEGetPoint contract and public 68K/PPC calling
   convention descriptions. Record exact citations before coding.
2. Read current MIT Multiversal TextEdit definitions and generator branches;
   determine whether upstream already changed since the Apps pinned image.
   Avoid a blanket change to every four-byte structure return.
3. Write a minimal original reproducer from that public contract. Capture stock
   declarations and generated call behavior on both targets. Existing Apps
   override results are supporting observations, not the sole specification.
4. Propose the smallest target-aware correction. Regenerate 68K and PowerPC
   headers/glue and Executor output; preserve 68K register/trap behavior and
   Executor representation. Review all generated differences.
5. Compile and link against generated interfaces without local overrides. Use
   host checks for generation consistency and type checks, and guest tests for
   actual ABI behavior. A compile pass is not runtime ABI proof.
6. On owned disposable guests with private writable disks and trusted read-only
   media, test empty, wrapped and edited text at multiple offsets. Record exact
   commits, compiler/image digests, guest settings, observed coordinates and
   failure/recovery. Keep guest media, proprietary material and captures out of
   Git. Record unmeasured 68K/PPC/Executor cases explicitly.
7. Obtain independent review of provenance and final behavior. Submit upstream
   only with explicit authorization and current policy checks. A Retro68 fork
   integration branch can then pin the tested Multiversal commit, preserving a
   reproducible path back to upstream. Apps shim retirement is a later change.

Current validation: upstream metadata, policies and fork parents inspected;
documentation-only plan reviewed with `git diff --check`. No generators,
toolchains, guests or runtime ABI behavior were tested by this preparation.
