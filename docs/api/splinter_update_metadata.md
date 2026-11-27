---
title: "splinter_update_metadata"
parent: "API Reference"
date: 2026-11-24
updated: 2026-11-24
---

## `splinter_update_metadata` Splinter API Reference

The purpose of `splinter_update_metadata` is to replace the store header's
vendor metadata block.

### Forward Declaration & Use

`int splinter_update_metadata(struct splinter_metadata metadata)` `<splinter.h>`

```c
struct splinter_metadata metadata = {0};
snprintf(metadata.vendor_name, sizeof(metadata.vendor_name),
         "Foomatic-Wondermodel");
snprintf(metadata.vendor_prefix, sizeof(metadata.vendor_prefix), "foo_");
metadata.vendor_ver[0] = 1;
metadata.vendor_ver[1] = 2;

int rc = splinter_update_metadata(metadata);
```

The update replaces the complete block. Read a header snapshot first when
changing one field so that existing metadata is preserved:

```c
splinter_header_snapshot_t snapshot = {0};
if (splinter_get_header_snapshot(&snapshot) == 0) {
    snprintf(snapshot.meta.vendor_prefix,
             sizeof(snapshot.meta.vendor_prefix), "foo_");
    splinter_update_metadata(snapshot.meta);
}
```

### Return & Error Behavior

Returns `0` on success. Returns `-1` and sets `errno` to `ENODEV` when no store
is currently open.

### See Also

[splinter_metadata](splinter_metadata.md),
[splinter_get_header_snapshot](splinter_get_header_snapshot.md)
