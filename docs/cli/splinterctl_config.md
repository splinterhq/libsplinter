---
title: "config"
parent: "Splinter CLI Reference"
date: 2026-06-30
updated: 2026-11-24
---

## `config` CLI User's Reference

The purpose of `config` is to display the current Splinter bus settings, change the
value-scrubbing mode, or read and update the store's vendor metadata.

### Arguments & Switches

| Argument / Switch | Required | Description |
| --- | --- | --- |
| (none) | No | With no arguments, displays the current bus settings and vendor metadata. |
| `av [0\|1\|2]` | No | Set automatic value scrubbing: `0` off, `1` hybrid, or `2` full scrub (“boil”). |
| `set <field> <value>` | No | Set a vendor metadata field. |
| `get <field>` | No | Print one vendor metadata field. |

### Vendor Metadata

The metadata is stored in the shared header and is available to every process
that opens the store. Newly created stores initialize all fields as unset.

| Field | Type / limit | Description |
| --- | --- | --- |
| `vendor_name` | string, 63 characters | Vendor or model name. |
| `vendor_prefix` | string, 31 characters | Vendor key prefix, such as `foo_`. |
| `vendor_ver.1` … `vendor_ver.4` | unsigned byte, `0`–`255` | Major, minor, patch, and build version components. `vendor_version.1` … `.4` are accepted aliases. |
| `vendor_template` | string, 255 characters | Description or example query template. |
| `vendor_deps` | string, 1023 characters | Dependencies, indexes, or other required resources. |
| `vendor_contact` | string, 127 characters | Contact information, such as an email address or URL. |
| `res_gp` | string, 1535 characters | Reserved general-purpose metadata space. |

String values must fit within the stated limit so that a terminating NUL byte
can be stored. An empty string clears a string field. Version components are
reported as `0` when unset.

### Example Uses

**Console:**
```
splinter_debug # config
magic:       1397049428
version:     4
slots:       1024
alignment:   64
max_val_sz:  4096
epoch:       12
auto_scrub : 1
vendor_name: unset
vendor_prefix: unset
vendor_ver:  unset
vendor_template: unset
vendor_deps: unset
vendor_contact: unset
res_gp: unset
res_gp_size: 1536
```

**Shell:**
```
$ splinterctl config
```

Set and read metadata from the shell:

```
$ splinterctl config set vendor_name Foomatic-Wondermodel
$ splinterctl config set vendor_prefix foo_
$ splinterctl config set vendor_ver.1 1
$ splinterctl config set vendor_ver.2 2
$ splinterctl config get vendor_name
Foomatic-Wondermodel
```

### Additional Information And Rationale

**Additional Info (Or None):**
The command uses the `av` token for automatic value scrubbing and routes it
to `splinter_set_mop()`; the value is validated to the range 0–2. Metadata
updates replace the corresponding field in the shared header while preserving
the other fields.

**Rationale (Or None):**
None

### See Also

**Related Commands (Or None):**
[head](splinterctl_head.md), [caps](splinterctl_caps.md)
