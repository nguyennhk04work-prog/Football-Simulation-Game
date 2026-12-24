# DOC-111 — MSN 2014/15 contextual-group photo candidates

- **Document ID:** DOC-111
- **Version:** 0.2.0
- **Status:** RESEARCH CANDIDATES — NOT APPROVED ARTWORK ASSETS
- **Date:** 2026-12-24
- **Parent baseline:** DOC-095, DOC-102, DOC-099, DOC-110
- **Scope:** Source-verified photographic candidates for the FC Barcelona MSN / 2014-15 moment family.

## 1. Target concept

- **Subjects:** Luis Suárez, Neymar Jr., Lionel Messi.
- **Moment:** Their celebrations after Messi's goal against Atlético Madrid at Camp Nou on 11 January 2015.
- **Source confirmation:** FC Barcelona's official article dated 25 January 2015 explicitly describes the three forwards running arm in arm after the goal that made the score 3-1.
- **Artwork composition:** `contextual_group`.
- **Reason:** The three players together are the defining subject. Do not isolate one player or remove teammates; preserve the iconic trio composition. Crop/layout may emphasize a target player only where the original pixels support it, without moving/replacing people or synthesizing anatomy.
- **PSCIS mapping:** Player/SeasonProfile/CardVariant IDs intentionally unresolved. Do not fabricate identifiers or assume a specific in-game card variant mapping.

## 2. Candidate A — FC Barcelona official iconic photograph

- **Candidate ID:** `msn-2015-atletico-arm-in-arm-fcbarcelona`
- **Source page:** https://www.fcbarcelona.com/en/football/first-team/noticies/1103799/surez-neymar-and-messi-in-an-iconic-photograph
- **Direct image URL:** https://www.fcbarcelona.com/photo-resources/2019/03/13/5c882168-e50b-4fda-a2b6-6287312fc385/VpEMnXlt.jpg?height=750&width=1200
- **Source publisher:** FC Barcelona official website.
- **Moment evidence:** Official article identifies Suárez, Neymar and Messi running arm in arm toward the main stand after Messi's 3-1 goal.
- **Visual review:** Previously inspected source image; all three players appear in Barcelona 2014/15 home kits in a running celebration, with stadium context.
- **Initial fit:** High for trio/MSN contextual-group artwork.
- **Review state:** `candidate`; original binary has not been ingested. Dimensions, checksum, crop/focal review and project asset validation remain outstanding.

## 3. Candidate B — AS gallery / Reuters photograph

- **Candidate ID:** `msn-2015-atletico-3-1-celebration-as-reuters-albert-gea`
- **Source page:** https://as.com/futbol/2015/01/11/album/1421000290_555002.html
- **Image URL (AS resized delivery):** https://img.asmedia.epimg.net/resizer/v2/CRFU2MIPHNOHXETI73JW3VEJ6Y.jpg?auth=22f65b310835e630f7d559b2110420b1bacad943782955d61589aff91520bc7a&width=360
- **Photographer / agency credit shown by AS:** ALBERT GEA / REUTERS.
- **Moment evidence:** AS labels the image “Luis Suárez, Neymar y Messi celebran el 3-1 anotado por Messi” in its match-day photo gallery. The gallery is dated 11 January 2015.
- **Visual inspection:** The displayed image shows all three players running toward the camera in a line, arms spread/linked in celebration. Their kits and the goal/stadium context are visible; framing includes most of each player's body. This is a strong `contextual_group` candidate and visually distinct from Candidate A.
- **Initial fit:** High for the trio moment. The 360px preview is not sufficient for final production quality assessment.
- **Review state:** `candidate`; only a resized preview has been visually inspected. Original/high-resolution binary, dimensions, checksum, crop/focal review and project asset validation remain outstanding.

## 4. Comparative assessment

| Criterion | Candidate A — FC Barcelona | Candidate B — AS / Reuters |
|---|---|---|
| Correct trio and moment | Official club account | Match-day gallery caption and agency credit |
| Composition | Arm-in-arm run; group narrative | Front-facing run; all three clearly visible |
| Body visibility | Previously observed broad body coverage | Most of each player visible in preview |
| Context | Camp Nou / stadium | Goal area / stadium |
| Source resolution verified locally | No | No; only 360px preview inspected |
| Current status | candidate | candidate |

Both candidates remain unapproved. Do not select a final master until original files can be inspected at usable resolution and compared under DOC-095.

## 5. Other corroborating research lead

Getty Images editorial listing for the same match:
https://www.gettyimages.co.uk/detail/news-photo/barcelonas-argentinian-forward-lionel-messi-barcelonas-news-photo/461347806

The listing identifies the three players celebrating during FC Barcelona vs Atlético Madrid on 11 January 2015 and credits LLUIS GENE / AFP. This is corroborating editorial metadata, not a repository asset.

## 6. Asset ingestion gate

A binary-capable ingestion path is still required. The GitHub contents connector writes UTF-8 text; Git blob APIs can accept base64, but the workflow still needs the actual downloaded bytes first. Attempts to download the FC Barcelona direct JPG and the AS image URL into the working container failed.

Before either candidate becomes a repository asset:
1. Obtain original image bytes using a working binary-capable source path.
2. Verify MIME, full image decode, actual dimensions, file size, SHA-256 and duplicate status.
3. Store untouched source master under the artwork inbox/master convention.
4. Create metadata using the existing artwork schema, with `composition.mode=contextual_group`, all review booleans false, and `status=candidate`.
5. Generate contact-sheet entries and conduct human DOC-095 review before approval/import.

No identity, crop, focal point, source rights, dimensions, checksums, or approval fields may be invented. Do not create placeholder JPGs or treat URLs/previews as local files.

## 7. Decision

Retain both candidates as high-confidence leads for the same MSN moment. Candidate A has the strongest official-club narrative provenance; Candidate B offers a distinct front-facing composition and explicit Reuters photographer credit. Continue with binary ingestion and full-resolution comparison. This document records research only; the real-photo library has not yet been populated.


## 8. Candidate C — AFP / Josep Lago (Getty Images editorial record)

- **Candidate ID:** `msn-2015-atletico-messi-suarez-neymar-josep-lago-afp`
- **Source page:** https://www.gettyimages.com.au/detail/news-photo/barcelonas-argentinian-forward-lionel-messi-is-news-photo/461347844
- **Source confirmation:** Getty's editorial caption identifies Messi being congratulated after scoring by Luis Suárez and Neymar during the same FC Barcelona vs Atlético Madrid match at Camp Nou on 11 January 2015.
- **Photographer / agency:** JOSEP LAGO / AFP.
- **Distinctiveness:** This is a separate editorial frame from Candidate A (Lluís Gene) and Candidate B (Albert Gea / Reuters). It depicts the immediate post-goal congratulations rather than the later arm-in-arm running pose.
- **Potential use:** A second MSN contextual-group story beat from the same match. It may suit a Messi-focused composition with Suárez and Neymar as supporting subjects, subject to inspection of the actual frame.
- **Visual review state:** Source caption and event identity verified; the full image has not been inspected at source resolution in this workflow. Do not infer crop, body visibility, exact pose or quality from the caption.
- **Review state:** `candidate`; binary not ingested, no local dimensions/checksum, no DOC-095 approval.

Candidate C is not a replacement for the iconic arm-in-arm photo. It expands the same match's candidate pool and should be compared only after the source image itself can be inspected.

## 9. Updated decision

The research set now contains three distinct source leads:
- Candidate A: FC Barcelona official image / arm-in-arm iconic run.
- Candidate B: Albert Gea / Reuters frame identified by AS as the trio celebrating Messi's 3-1.
- Candidate C: Josep Lago / AFP frame of Suárez and Neymar congratulating Messi.

Candidate A remains the strongest documented match for the iconic MSN arm-in-arm moment. Candidate B is a separate Reuters composition. Candidate C is a distinct immediate post-goal moment. None is a repository image asset or approved artwork. Continue binary ingestion and full-resolution visual comparison; do not mark the library populated.
