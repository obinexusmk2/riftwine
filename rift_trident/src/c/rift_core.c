/**
 * @file rift_core.c
 * @brief RIFT Core Implementation - Obi (Heart/Soul), Eze (Power), Uche (Knowledge)
 */

#include <rift/rift.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <stdarg.h>
#include <ctype.h>
#include <math.h>

/* ============================================================================
 * Logging
 * ============================================================================ */
void rift_log(const char *level, const char *format, ...) {
    va_list args;
    fprintf(stderr, "[RIFT:%s] ", level);
    va_start(args, format);
    vfprintf(stderr, format, args);
    va_end(args);
    fprintf(stderr, "\n");
}

/* ============================================================================
 * Obi (Heart/Soul) Operations
 * ============================================================================ */
RiftObi* rift_obi_create(void) {
    RiftObi *obi = (RiftObi*)calloc(1, sizeof(RiftObi));
    if (!obi) {
        rift_log("ERROR", "Failed to allocate Obi");
        return NULL;
    }
    
    obi->root = NULL;
    obi->knowledge_base = NULL;
    obi->heartbeat = RIFT_POLARITY_POSITIVE;
    obi->node_count = 0;
    obi->registry = NULL;
    
    rift_log("INFO", "Obi created (Heart/Soul initialized)");
    return obi;
}

void rift_obi_destroy(RiftObi *obi) {
    if (!obi) return;
    
    /* Note: Recursive cleanup of nodes would go here */
    free(obi);
    rift_log("INFO", "Obi destroyed");
}

int rift_obi_heartbeat(RiftObi *obi) {
    if (!obi) return -1;
    
    /* Check system health */
    int health = 100;
    
    if (obi->heartbeat == RIFT_POLARITY_NEGATIVE) {
        health -= 50;
    } else if (obi->heartbeat == RIFT_POLARITY_EPSILON) {
        health -= 25;
    }
    
    if (!obi->root) {
        health -= 30;
    }
    
    return health > 0 ? health : 0;
}

/* ============================================================================
 * Eze (Power/Leader) Node Operations
 * ============================================================================ */
RiftEzeNode* rift_eze_create(const char *name, RiftVersion version, TridentPole pole) {
    RiftEzeNode *node = (RiftEzeNode*)calloc(1, sizeof(RiftEzeNode));
    if (!node) {
        rift_log("ERROR", "Failed to allocate Eze node");
        return NULL;
    }
    
    strncpy(node->name, name, sizeof(node->name) - 1);
    node->version = version;
    node->incoming[0] = NULL;
    node->incoming[1] = NULL;
    node->outgoing = NULL;
    node->is_bound = false;
    node->polarity = RIFT_POLARITY_EPSILON;
    node->pole = pole;
    node->data = NULL;
    node->data_size = 0;
    
    rift_log("INFO", "Eze node created: %s (pole: %s)", name, rift_pole_tostring(pole));
    return node;
}

void rift_eze_destroy(RiftEzeNode *node) {
    if (!node) return;
    
    if (node->data && node->data_size > 0) {
        free(node->data);
    }
    
    free(node);
}

bool rift_eze_connect(RiftEzeNode *target, RiftEzeNode *source, int incoming_idx) {
    if (!target || !source || incoming_idx < 0 || incoming_idx > 1) {
        return false;
    }
    
    target->incoming[incoming_idx] = source;
    source->outgoing = target;
    
    rift_log("INFO", "Connected %s -> %s (slot %d)", source->name, target->name, incoming_idx);
    return true;
}

bool rift_eze_consensus(RiftEzeNode *node) {
    if (!node) return false;
    
    /* 2-of-2 Consensus Rule: Need both inputs */
    if (!node->incoming[0] || !node->incoming[1]) {
        rift_log("WARN", "Consensus failed for %s: missing inputs", node->name);
        return false;
    }
    
    /* Check version identity */
    RiftVersion v1 = node->incoming[0]->version;
    RiftVersion v2 = node->incoming[1]->version;
    
    bool versions_match = (
        v1.major == v2.major &&
        v1.major_state == v2.major_state &&
        v1.minor == v2.minor &&
        v1.minor_state == v2.minor_state &&
        v1.patch == v2.patch &&
        v1.patch_state == v2.patch_state
    );
    
    /* Check polarity coherence */
    bool polarity_coherent = (
        node->incoming[0]->polarity == node->incoming[1]->polarity
    );
    
    bool consensus = versions_match && polarity_coherent;
    
    if (consensus) {
        rift_log("INFO", "Consensus achieved for %s", node->name);
    } else {
        rift_log("WARN", "Consensus failed for %s: versions=%s, polarity=%s", 
                 node->name, versions_match ? "match" : "differ",
                 polarity_coherent ? "coherent" : "incoherent");
    }
    
    return consensus;
}

bool rift_eze_bind(RiftEzeNode *node) {
    if (!node) return false;
    
    if (rift_eze_consensus(node)) {
        node->is_bound = true;
        node->version = node->incoming[0]->version;
        node->polarity = node->incoming[0]->polarity;
        rift_log("INFO", "Node %s bound successfully", node->name);
        return true;
    } else {
        node->is_bound = false;
        node->polarity = RIFT_POLARITY_NEGATIVE;
        rift_log("WARN", "Node %s unbound (fault state)", node->name);
        return false;
    }
}

ConsensusResult rift_eze_resolve(RiftEzeNode *node) {
    ConsensusResult result = {0};
    result.node = node;
    result.confidence = 0.0;
    
    if (!node) {
        result.status = CONSENSUS_FAULT;
        strcpy(result.message, "Null node");
        return result;
    }
    
    if (rift_eze_bind(node)) {
        result.status = CONSENSUS_BOUND;
        result.confidence = 1.0;
        snprintf(result.message, sizeof(result.message), "Node %s resolved successfully", node->name);
    } else {
        result.status = CONSENSUS_UNBOUND;
        result.confidence = 0.0;
        snprintf(result.message, sizeof(result.message), "Node %s failed to resolve", node->name);
    }
    
    return result;
}

/* ============================================================================
 * Uche (Knowledge) Operations
 * ============================================================================ */
RiftUche* rift_uche_create(void *data, size_t size, RiftPolarity polarity) {
    RiftUche *uche = (RiftUche*)malloc(sizeof(RiftUche));
    if (!uche) return NULL;
    
    uche->data = malloc(size);
    if (!uche->data) {
        free(uche);
        return NULL;
    }
    
    memcpy(uche->data, data, size);
    uche->size = size;
    uche->polarity = polarity;
    strcpy(uche->context, "default");
    
    return uche;
}

void rift_uche_destroy(RiftUche *uche) {
    if (!uche) return;
    
    if (uche->data) {
        free(uche->data);
    }
    free(uche);
}

bool rift_uche_update(RiftUche *uche, void *data, size_t size) {
    if (!uche || !data) return false;
    
    void *new_data = realloc(uche->data, size);
    if (!new_data) return false;
    
    uche->data = new_data;
    memcpy(uche->data, data, size);
    uche->size = size;
    
    return true;
}

/* ============================================================================
 * SemVerX Operations
 * ============================================================================ */
static SemVerState parse_state(const char *state_str) {
    if (strcmp(state_str, "legacy") == 0) return SEMVER_LEGACY;
    if (strcmp(state_str, "experimental") == 0) return SEMVER_EXPERIMENTAL;
    if (strcmp(state_str, "beta") == 0) return SEMVER_BETA;
    if (strcmp(state_str, "stable") == 0) return SEMVER_STABLE;
    if (strcmp(state_str, "lts") == 0) return SEMVER_LTS;
    return SEMVER_STABLE;
}

RiftVersion rift_semver_parse(const char *version_string) {
    RiftVersion version = {0};
    char buffer[256];
    strncpy(buffer, version_string, sizeof(buffer) - 1);
    
    /* Format: major.state.minor.state.patch.state or major.minor.patch */
    char *tokens[7];
    int count = 0;
    char *token = strtok(buffer, ".");
    
    while (token && count < 7) {
        tokens[count++] = token;
        token = strtok(NULL, ".");
    }
    
    if (count >= 1) {
        version.major = (uint32_t)atoi(tokens[0]);
        version.major_state = SEMVER_STABLE;
    }
    if (count >= 2) {
        /* Check if second token is a state or number */
        if (isdigit(tokens[1][0])) {
            version.minor = (uint32_t)atoi(tokens[1]);
            version.minor_state = SEMVER_STABLE;
        } else {
            version.major_state = parse_state(tokens[1]);
            if (count >= 3) {
                version.minor = (uint32_t)atoi(tokens[2]);
            }
        }
    }
    if (count >= 3 && isdigit(tokens[1][0])) {
        version.patch = (uint32_t)atoi(tokens[2]);
        version.patch_state = SEMVER_STABLE;
    }
    if (count >= 4) {
        version.patch = (uint32_t)atoi(tokens[2]);
        version.patch_state = parse_state(tokens[3]);
    }
    
    version.polarity = RIFT_POLARITY_POSITIVE;
    return version;
}

int rift_semver_compare(RiftVersion a, RiftVersion b) {
    if (a.major != b.major) return (int)(a.major - b.major);
    if (a.major_state != b.major_state) return (int)(a.major_state - b.major_state);
    if (a.minor != b.minor) return (int)(a.minor - b.minor);
    if (a.minor_state != b.minor_state) return (int)(a.minor_state - b.minor_state);
    if (a.patch != b.patch) return (int)(a.patch - b.patch);
    if (a.patch_state != b.patch_state) return (int)(a.patch_state - b.patch_state);
    return 0;
}

char* rift_semver_tostring(RiftVersion version, char *buffer, size_t buflen) {
    const char *states[] = {"legacy", "experimental", "beta", "stable", "lts"};
    
    snprintf(buffer, buflen, "%d.%s.%d.%s.%d.%s",
             version.major, states[version.major_state],
             version.minor, states[version.minor_state],
             version.patch, states[version.patch_state]);
    
    return buffer;
}

bool rift_semver_compatible(RiftVersion a, RiftVersion b) {
    return (a.major == b.major);
}

/* ============================================================================
 * Utility Functions
 * ============================================================================ */
const char* rift_polarity_tostring(RiftPolarity p) {
    switch (p) {
        case RIFT_POLARITY_POSITIVE: return "POSITIVE(+)";
        case RIFT_POLARITY_NEGATIVE: return "NEGATIVE(-)";
        case RIFT_POLARITY_EPSILON:  return "EPSILON(0)";
        case RIFT_POLARITY_UNBOUND:  return "UNBOUND(?)";
        default: return "UNKNOWN";
    }
}

const char* rift_pole_tostring(TridentPole pole) {
    switch (pole) {
        case TRIDENT_POLE_X: return "X(Upload/Local)";
        case TRIDENT_POLE_Y: return "Y(Runtime)";
        case TRIDENT_POLE_Z: return "Z(Backup/Remote)";
        default: return "UNKNOWN";
    }
}

const char* rift_consensus_tostring(ConsensusStatus status) {
    switch (status) {
        case CONSENSUS_UNBOUND: return "UNBOUND";
        case CONSENSUS_BOUND: return "BOUND";
        case CONSENSUS_FAULT: return "FAULT";
        case CONSENSUS_PENDING: return "PENDING";
        default: return "UNKNOWN";
    }
}
