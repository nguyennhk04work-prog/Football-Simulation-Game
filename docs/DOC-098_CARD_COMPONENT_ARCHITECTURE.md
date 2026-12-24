# DOC-098 — Card Component Architecture and Presentation Contracts

- **Mã:** DOC-098
- **Phiên bản:** 1.0.0
- **Trạng thái:** IMPLEMENTATION ARCHITECTURE BASELINE — CHƯA PHẢI UNREAL IMPLEMENTATION
- **Ngày:** 2026-12-24
- **Phụ thuộc:** PSCIS, DOC-095, DOC-096, DOC-097, DOC-099.

## 1. Mục tiêu

Định nghĩa component boundaries để Player Card, Manager Card, Collection Grid và Card Detail dùng chung nền tảng mà không trộn dữ liệu identity, season profile, variant và inventory. Đây là kiến trúc presentation/application; không tạo schema domain mới và không tuyên bố Unreal widgets đã tồn tại.

## 2. Layer boundaries

- **Domain:** sở hữu semantics và invariants của Player/Manager, Season Profile, Card Variant, Card Inventory.
- **Application:** cung cấp query/read models và command endpoints; áp dụng SaveProfile context và quyền truy cập.
- **Asset service/infrastructure:** resolve asset ID, availability, availability/source status và rendition metadata.
- **Presentation:** render view models, điều hướng và phát command qua application boundary.
- Presentation không đọc persistence trực tiếp, không tự join PSCIS, không tính OVR/attributes/tactical effect, không tự thay đổi ownership.

## 3. Component tree đề xuất

```text
SeasonHub
└── SeasonCollectionScreen
    ├── CollectionHeader
    ├── CollectionTabs
    ├── CollectionFilterBar
    ├── CollectionGrid
    │   └── CardTile
    │       ├── CardArtwork
    │       ├── CardIdentity
    │       ├── PlayerPerformanceSummary (Player only)
    │       ├── ManagerTacticalSummary (Manager only)
    │       ├── SeasonSeriesMark
    │       └── OwnershipIndicator
    └── CollectionStatePanel

CardDetailScreen
├── CardDetailHeader
├── CardHero
│   └── CardArtwork
├── PlayerCardInformation OR ManagerCardInformation
├── SeasonVariantInformation
├── OwnershipInformation
└── CardDetailActions (only application-supported actions)
```

Component names are logical boundaries, not claims about concrete UMG class names.

## 4. Shared versus specialized components

Shared:
- CardArtwork: consumes asset presentation descriptor and rendition request.
- CardIdentity: display name and identity-safe labels.
- SeasonSeriesMark: visual taxonomy presentation.
- OwnershipIndicator: renders Owned/NotOwned/Multiple/Unavailable/Unknown.
- CardTile: composes shared parts using a discriminated card view model.
- CollectionStatePanel: loading, empty, offline, error and unavailable states.

Player-only:
- PlayerPerformanceSummary: domain-provided OVR, position and permitted attribute summary.
- PlayerCardInformation: Player Season Profile and player-specific data.

Manager-only:
- ManagerTacticalSummary: domain-provided tactical identity.
- ManagerCardInformation: Manager Season Profile, formation and tactical dimensions.

Do not build a universal attribute-bar component that forces Manager tactics into Player attribute semantics.

## 5. View-model contracts

Use discriminated unions at the application/presentation boundary:

- `PlayerCardViewModel`: cardVariantId, playerId, seasonProfileId, displayName, artworkDescriptor, OVR (optional authoritative value), position, attributes (optional authoritative collection), ownershipState, inventoryCount.
- `ManagerCardViewModel`: cardVariantId, managerId, managerSeasonProfileId, displayName, artworkDescriptor, tacticalSummary, formation (optional), ownershipState, inventoryCount.
- `CardArtworkDescriptor`: assetId, availabilityState, rightsState, renditionSet, focalPoint, sourceReference.
- `OwnershipState`: owned, notOwned, multiple, unavailable, unknown.
- `CollectionQueryState`: loading, ready, empty, offlineWithLocalData, offlineWithoutData, error.

These are interface-level proposals. Field names/types must be mapped to the approved domain/application contracts before implementation. Never use display name, image URL or array index as identity key.

## 6. Stable identity and list behavior

- Card Variant uses stable variant ID.
- Card Inventory instance uses stable inventory ID.
- Collection list keys must use the identity corresponding to the row type.
- Multiple inventory instances of one variant remain distinguishable when the UX is in instance-management context.
- Catalog mode may group by variant, but ownership count must come from authoritative inventory query.
- Reordering/filtering must not mutate or recreate domain identities.

## 7. Query and command flow

Read flow:
1. Screen requests collection/detail query through application interface.
2. Application resolves active SaveProfile and permitted catalog scope.
3. Domain/application constructs authoritative view model.
4. Asset service resolves rendition and asset state.
5. Presentation renders state; it does not infer missing values.

Write flow:
1. User invokes a visible action.
2. Presentation sends typed command through application boundary.
3. Application/domain validates and returns success/failure plus updated read model.
4. Presentation updates only from returned result/query.
No direct mutation of domain object or local fake success state.

## 8. Asset presentation contract

Artwork is referenced by stable asset ID, not by player identity and not by a guessed filesystem path. Asset descriptor carries:
- asset ID and revision;
- source reference and availability state;
- subject/variant association;
- crop focal point;
- supported renditions;
- import/availability state;
- content hash.

A missing or removed asset must not silently fall back to another player's photo. Use a neutral placeholder and visible unavailable state as appropriate. Player images must pass DOC-095.

## 9. State model

Every screen/component must explicitly handle:
- Loading.
- Ready.
- Empty collection.
- No filter results.
- Offline with cached data.
- Offline without cached data.
- Partial asset failure.
- Unavailable/removed.
- Query/action error.
- Unknown ownership.

Unknown is not NotOwned. Missing OVR/attribute is not zero. A failed asset is not a substitute identity.

## 10. Accessibility and input

- Every interactive tile has one predictable focus target and accessible label.
- Gamepad/keyboard navigation order follows visual reading order.
- Ownership and availability communicate with text/icon as well as color.
- Reduced-motion and low-effects preferences are propagated from a shared presentation settings source.
- Focus state must remain visible over all series skins.

## 11. Performance policy

- Collection uses thumbnail renditions; detail hero may request higher-resolution rendition.
- Do not decode every full-resolution image when opening collection.
- Asset loading is asynchronous and cancellable when screen context changes.
- Cache keys include asset ID, revision and rendition, never just player ID.
- Virtualization/pooling is preferred for long collections.
- Concrete memory, texture and frame-time budgets require Unreal target-device profiling.

## 12. Testing strategy

Unit tests:
- View-model mapping for Player and Manager variants.
- Ownership state mapping, including unknown and multiple.
- Missing OVR/attributes and missing tactical dimensions.
- Asset rights/availability mapping.
- Stable key behavior.

Component tests:
- Player and Manager card composition.
- Collection filters and sorting driven by query result.
- Loading/empty/offline/error states.
- Reduced-motion and focus visibility.

Integration tests:
- Application query uses active SaveProfile.
- Card Variant and Card Inventory are not conflated.
- No presentation write bypasses application/domain command.
- Asset resolution cannot substitute a different identity.

Visual tests:
- Each series skin at tile/detail sizes.
- Bright/dark artwork.
- Vietnamese and long localized names.
- Reduced-motion and low-effects.
- Missing/restricted artwork.

## 13. Implementation sequence

1. Freeze/map approved read-model contract.
2. Implement token registry loader and theme data asset.
3. Implement CardArtwork + fallback.
4. Implement shared CardTile shell.
5. Implement Player and Manager specializations.
6. Implement Collection Grid and state panel.
7. Implement Card Detail compositions.
8. Add controller navigation and accessibility.
9. Add automation, visual regression and target-device profiling.

Do not begin gameplay/economy actions until their domain commands and decisions exist.
