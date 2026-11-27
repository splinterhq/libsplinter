---
title: "splinter_metadata"
parent: "API Reference"
date: 2026-11-24
updated: 2026-11-24
---

## `struct splinter_metadata` Reference

`struct splinter_metadata` is the fixed-size vendor metadata block embedded in
the shared store header. It is copied by
[`splinter_get_header_snapshot`](splinter_get_header_snapshot.md) and updated
with [`splinter_update_metadata`](splinter_update_metadata.md). A newly created
store initializes the block to an unset state.

### Definition

```c
struct splinter_metadata {
    char vendor_name[64];
    char vendor_prefix[32];
    uint8_t vendor_ver[4];
    char vendor_template[256];
    char vendor_deps[1024];
    char vendor_contact[128];
    const char res_gp[1536];
};
```

### Fields

| Field | Description |
| --- | --- |
| `vendor_name` | Vendor or model name. |
| `vendor_prefix` | Vendor key prefix, for example `foo_`. |
| `vendor_ver[4]` | Major, minor, patch, and build version components. |
| `vendor_template` | Description or example of how the model should be queried. |
| `vendor_deps` | Dependencies, external indexes, or other resources to load or verify. |
| `vendor_contact` | Vendor contact information. |
| `res_gp` | Reserved space for future general-purpose metadata. |

All string fields are NUL-terminated. The reserved field must not be used by
clients as its contents and layout may be assigned in a future version.
