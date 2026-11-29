/**
 * Copyright 2025 Tim Post
 * License: Apache 2 (MIT available upon request to timthepost@protonmail.com)
 *
 * @file splinter_cli_cmd_config.c
 * @brief Implements the CLI 'config' command.
 */

#include <stdio.h>
#include <string.h>
#include <stdalign.h>
#include <errno.h>
#include <limits.h>
#include <stdlib.h>
#include "splinter_cli.h"

static const char *modname = "config";

static const char *metadata_string(const char *value) {
    return value[0] != '\0' ? value : "unset";
}

static int metadata_version_index(const char *field) {
    const char *prefix = "vendor_ver.";
    const char *long_prefix = "vendor_version.";
    const char *suffix;
    char *end = NULL;
    long index;

    if (strncmp(field, prefix, strlen(prefix)) == 0) {
        suffix = field + strlen(prefix);
    } else if (strncmp(field, long_prefix, strlen(long_prefix)) == 0) {
        suffix = field + strlen(long_prefix);
    } else {
        return -1;
    }

    errno = 0;
    index = strtol(suffix, &end, 10);
    if (errno != 0 || end == suffix || *end != '\0' || index < 1 || index > 4) {
        return -1;
    }
    return (int) index - 1;
}

static int metadata_version_value(const char *value, uint8_t *out) {
    char *end = NULL;
    unsigned long number;

    errno = 0;
    number = strtoul(value, &end, 10);
    if (errno != 0 || end == value || *end != '\0' || number > UINT8_MAX) {
        return -1;
    }
    *out = (uint8_t) number;
    return 0;
}

static int set_metadata_field(struct splinter_metadata *meta,
                              const char *field, const char *value) {
    char *destination = NULL;
    size_t capacity = 0;

    if (strcmp(field, "vendor_name") == 0) {
        destination = meta->vendor_name;
        capacity = sizeof(meta->vendor_name);
    } else if (strcmp(field, "vendor_prefix") == 0) {
        destination = meta->vendor_prefix;
        capacity = sizeof(meta->vendor_prefix);
    } else if (strcmp(field, "vendor_contact") == 0) {
        destination = meta->vendor_contact;
        capacity = sizeof(meta->vendor_contact);
    } else if (strcmp(field, "vendor_deps") == 0) {
        destination = meta->vendor_deps;
        capacity = sizeof(meta->vendor_deps);
    } else if (strcmp(field, "vendor_template") == 0) {
        destination = meta->vendor_template;
        capacity = sizeof(meta->vendor_template);
    } else if (strcmp(field, "res_gp") == 0) {
        destination = meta->res_gp;
        capacity = sizeof(meta->res_gp);
    } else {
        int index = metadata_version_index(field);
        uint8_t version;

        if (index < 0 || metadata_version_value(value, &version) != 0) {
            fprintf(stderr, "Invalid metadata field or value: %s %s\n", field, value);
            return -1;
        }
        meta->vendor_ver[index] = version;
        return 0;
    }

    if (strlen(value) >= capacity) {
        fprintf(stderr, "Value for %s is too long (maximum %zu bytes)\n",
                field, capacity - 1);
        return -1;
    }
    memcpy(destination, value, strlen(value) + 1);
    return 0;
}

static int show_metadata_field(const struct splinter_metadata *meta,
                               const char *field) {
    if (strcmp(field, "vendor_name") == 0) {
        puts(metadata_string(meta->vendor_name));
    } else if (strcmp(field, "vendor_prefix") == 0) {
        puts(metadata_string(meta->vendor_prefix));
    } else if (strcmp(field, "vendor_contact") == 0) {
        puts(metadata_string(meta->vendor_contact));
    } else if (strcmp(field, "vendor_deps") == 0) {
        puts(metadata_string(meta->vendor_deps));
    } else if (strcmp(field, "vendor_template") == 0) {
        puts(metadata_string(meta->vendor_template));
    } else if (strcmp(field, "res_gp") == 0) {
        puts(metadata_string(meta->res_gp));
    } else {
        int index = metadata_version_index(field);
        if (index < 0) {
            fprintf(stderr, "Invalid metadata field: %s\n", field);
            return -1;
        }
        printf("%u\n", meta->vendor_ver[index]);
    }
    return 0;
}

static void show_metadata(const struct splinter_metadata *meta) {
    int version_unset = meta->vendor_ver[0] == 0 &&
                       meta->vendor_ver[1] == 0 &&
                       meta->vendor_ver[2] == 0 &&
                       meta->vendor_ver[3] == 0;

    printf("vendor_name: %s\n", metadata_string(meta->vendor_name));
    printf("vendor_prefix: %s\n", metadata_string(meta->vendor_prefix));
    if (version_unset) {
        puts("vendor_ver:  unset");
    } else {
        printf("vendor_ver:  %u.%u.%u.%u\n",
               meta->vendor_ver[0], meta->vendor_ver[1],
               meta->vendor_ver[2], meta->vendor_ver[3]);
    }
    printf("vendor_template: %s\n", metadata_string(meta->vendor_template));
    printf("vendor_deps: %s\n", metadata_string(meta->vendor_deps));
    printf("vendor_contact: %s\n", metadata_string(meta->vendor_contact));
    printf("res_gp: %s\n", metadata_string(meta->res_gp));
    printf("res_gp_size: %zu\n", sizeof(meta->res_gp));
}

void help_cmd_config(unsigned int level) {
    (void) level;
    printf("Usage: %s\n       %s [feature_flag] [flag_value]\n", modname, modname);
    printf("If no other arguments are given, %s displays the current bus settings.\n", modname);
    printf("Supported flags:\n");
    printf("\t\"av\" -> 0, 1 or 2\n");
    printf("\t\"set\"/\"get\" -> vendor_name, vendor_prefix, vendor_ver.1-4, vendor_template, vendor_deps, vendor_contact, res_gp\n\n");
    return;
}

static void show_bus_config(void) {
    splinter_header_snapshot_t snap = {0};

    splinter_get_header_snapshot(&snap);

    printf("magic:       %u\n", snap.magic);
    printf("version:     %u\n", snap.version);
    printf("slots:       %u\n", snap.slots);
    printf("alignment:   %zu\n", alignof(struct splinter_slot));
    printf("max_val_sz:  %u\n", snap.max_val_sz);
    printf("epoch:       %lu\n", snap.epoch);
    printf("auto_scrub : %u\n", (snap.core_flags & SPL_SYS_AUTO_SCRUB) == 1 ? 1 : 0);
    show_metadata(&snap.meta);
    puts("");
    
    return;
}

int cmd_config(int argc, char *argv[]) {
    if (argc == 1) {
        show_bus_config();
        return 0;
    }

    if (argc == 3 && strcmp(argv[1], "av") == 0) {
        int opt = cli_safer_atoi(argv[2]);
        if (opt > 2 || opt < 0) {
            fprintf(stderr, "Invalid setting flag (0 = off, 1 = hybrid, 2 = boil)");
            return 1;
        }
        return splinter_set_mop(opt);
    }

    if (argc == 4 && strcmp(argv[1], "set") == 0) {
        splinter_header_snapshot_t snap = {0};
        if (splinter_get_header_snapshot(&snap) != 0) {
            perror("splinter_get_header_snapshot");
            return 1;
        }
        if (set_metadata_field(&snap.meta, argv[2], argv[3]) != 0) {
            return 1;
        }
        if (splinter_update_metadata(snap.meta) != 0) {
            perror("splinter_update_metadata");
            return 1;
        }
        return 0;
    }

    if (argc == 3 && strcmp(argv[1], "get") == 0) {
        splinter_header_snapshot_t snap = {0};
        if (splinter_get_header_snapshot(&snap) != 0) {
            perror("splinter_get_header_snapshot");
            return 1;
        }
        return show_metadata_field(&snap.meta, argv[2]) == 0 ? 0 : 1;
    }

    if (argc > 1 && strcmp(argv[1], "av") != 0 &&
        strcmp(argv[1], "set") != 0 && strcmp(argv[1], "get") != 0) {
        fprintf(stderr, "Invalid configuration token: %s\n", argv[1]);
        return 1;
    }

    help_cmd_config(1);
    
    return 1;
}
