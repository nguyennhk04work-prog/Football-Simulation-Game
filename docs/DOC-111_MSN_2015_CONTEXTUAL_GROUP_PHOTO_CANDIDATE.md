# DOC-111 — MSN 2014/15 contextual-group photo candidate

- **Document ID:** DOC-111
- **Version:** 0.1.0
- **Status:** RESEARCH CANDIDATE — NOT AN APPROVED ARTWORK ASSET
- **Date:** 2026-12-24
- **Parent baseline:** DOC-095, DOC-102, DOC-099, DOC-110
- **Scope:** One source-verified photographic candidate for the FC Barcelona MSN / 2014-15 moment family.

## 1. Target concept

- **Subjects:** Luis Suárez, Neymar Jr., Lionel Messi.
- **Moment:** Their celebrated arm-in-arm run after Messi's goal against Atlético Madrid at Camp Nou on 11 January 2015.
- **Source confirmation:** FC Barcelona's official article dated 25 January 2015 explicitly describes the three forwards running arm in arm after the goal that made the score 3-1.
- **Artwork composition:** `contextual_group`.
- **Reason:** The three players together are the defining subject of the image. Do not isolate one player or remove the teammates; preserve the iconic trio composition. For an individual card variant, a target player may be visually emphasized by crop/layout only if the original pixels support it, without moving/replacing people or synthesizing anatomy.
- **PSCIS mapping:** Player/SeasonProfile/CardVariant IDs intentionally unresolved. Do not fabricate identifiers or assume a specific in-game card variant mapping.

## 2. Primary photo candidate

- **Candidate ID:** `msn-2015-atletico-arm-in-arm-fcbarcelona`
- **Source page:** https://www.fcbarcelona.com/en/football/first-team/noticies/1103799/surez-neymar-and-messi-in-an-iconic-photograph
- **Direct image URL:** https://www.fcbarcelona.com/photo-resources/2019/03/13/5c882168-e50b-4fda-a2b6-6287312fc385/VpEMnXlt.jpg?height=750&width=1200
- **Source publisher:** FC Barcelona official website.
- **Moment evidence:** Official article says Messi scored against Atlético Madrid on 11 January 2015 and identifies the photograph as Suárez, Neymar and Messi running arm in arm toward the main stand at Camp Nou.
- **Visual inspection:** The opened source image shows all three players in Barcelona 2014/15 home kits, in a celebratory running pose, with upper/lower body and stadium context visible. It is a strong composition match for a contextual-group card.
- **Initial fit:** High for a trio/MSN group artwork; not automatically suitable for an isolated individual-player card.
- **Review state:** `candidate`; identity and moment are source-supported, but DOC-095 visual review, crop/focal review, binary download, image integrity, checksum, exact dimensions, and project asset validation remain outstanding.

## 3. Alternative research leads (not selected)

1. Getty Images editorial listing for the same FC Barcelona vs Atlético Madrid match on 11 January 2015:
   https://www.gettyimages.co.uk/detail/news-photo/barcelonas-argentinian-forward-lionel-messi-barcelonas-news-photo/461347786
   The listing identifies the three players and photographer Lluis Gene / AFP. It is a useful cross-check, not a project asset.
2. FC Barcelona 2014/15 season report PDF:
   https://media3.fcbarcelona.com/media/asset_publics/resources/000/199/374/original/MEMORIA_CLUB_14_15_CASTELLANO.v1448467303.pdf#page=16
   Contains period imagery, but the described trio selfie is not a substitute for the in-match celebration candidate above.

## 4. Asset ingestion gate

The current GitHub contents connector available to this workflow writes UTF-8 text files only; it does not upload arbitrary binary image bytes. Therefore this record does **not** claim that the JPG has been downloaded into the repository.

Before this candidate can become a repository asset:
1. Obtain the original image bytes from the direct source URL using a binary-capable ingestion path.
2. Verify MIME, full image decode, actual dimensions, file size, SHA-256 and duplicate status.
3. Store the untouched source master under the artwork inbox/master convention.
4. Create metadata using the existing artwork schema, with `composition.mode=contextual_group`, all review booleans false, and `status=candidate`.
5. Generate a contact-sheet entry and conduct human DOC-095 review before any approval or import.

No identity, crop, focal point, source rights, or approval fields may be invented. Do not create a placeholder JPG or treat a URL as a local file.

## 5. Decision

Retain this as the first high-confidence MSN photo lead. Continue discovering alternatives, but prefer this exact official-source photograph for the trio moment unless a visually stronger, better-framed source is found. This document is a source research record only, not completion of the real-photo library population.
