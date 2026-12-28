# SWEXAI engineering way of working

**Framework:** V1.7 | **Date:** 2026-12-28 | **Status:** adopted documentation organization (not product approval)

## Ownership and navigation

Product-first: standalone and industrial have separate requirements, safety and releases. Development describes prototypes and bench activities; production describes product-intent design. Platform is common only after reusable responsibilities/interfaces are identified and verified. Knowledge contains theory, experiments and learning, including basic concepts. Use README indexes and shallow hierarchy; add files only when meaningful.

## Standards-informed lifecycle

Tailor [standards and practices](standards.md) to a small engineering team. Use iterative V-model: needs → requirements → architecture → design → implementation → component/integration/system verification → validation → release. Repeat as evidence changes. POC/EVT/DVT/PVT/mass production are internal maturity labels, not mandatory ISO stages. Current work is POC/early engineering verification, no approved powered motor or product release.

## Record types

| Record | Purpose |
|---|---|
| Requirements | Unique IDs, measurable criterion, rationale, source, status, verification link |
| Architecture | Scope, stakeholders, concerns, views, boundaries, interfaces and design rationale |
| ADR | Globally unique ID; context, alternatives, decision, consequences, validation, references |
| Development design | Actual configuration, wiring, procedures, hazards and blockers |
| Production design | Product-intent design and DFM/DFT; distinguish candidates from released parts |
| Verification | Test ID, requirement, configuration, instrument, method, expected/actual, result and evidence |
| Release baseline | Exact PCB, firmware commit, mechanical revisions, BOM, test evidence, residual risk and approval |
| Knowledge | Concept, theory, illustration/example, SWEXAI application, misconceptions, sources; distinguish observed from untested |

## Document control

Significant controlled records include title, ID or stable path, revision, date, product/lifecycle, owner and status; record applicable hardware/firmware revisions. Document maturity (Draft/In Review/Approved/Superseded) is independent of engineering maturity (Concept/Designed/Implemented/Verified/Validated/Released). Acceptance of a decision never releases hardware. Preserve failed tests and prior evidence; correct with traceable addenda. Git is the change history; tag or otherwise freeze physical configuration baselines when released. Do not silently overwrite measured results or change historic IDs.

## Decision and learning workflow

Place ADRs near their scope (global, platform, standalone system, development, production). Maintain [one central index](adr/README.md); never duplicate an ADR. Record new concepts in [knowledge](knowledge/README.md), even if elementary. For a technical task consider: knowledge, decision, design, verification. Record only those relevant. Separate manufacturer ratings from assumptions and measurements.

## Quality gates

Review links, IDs, scope and maturity before committing. Maintain requirement → design → test → evidence traceability. Keep actual KiCad/CAD/firmware sources under version control; diagrams and PDFs are derived artifacts, not parallel authorities. Future CI: Markdown/link checks, unique ADR IDs, metadata, firmware builds/tests, ERC/DRC and release consistency. This migration does not install or run CI. Before commercial release, assess legal applicability, risk, standards, manufacturing and user instructions; see product compliance record.

## Migration policy

Existing evidence and historic documents are retained. Working copies moved to the appropriate product or platform; old Markdown locations link to new copies. Legacy specs, operator manual, PDFs and diagram sources remain historical at original paths; reconcile before reuse. No source code or KiCad changes as part of this reorganization.
