/**
 * @file trident_core.c
 * @brief Trident Three-Pole Consensus Implementation
 */

#include <rift/trident.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <math.h>

/* ============================================================================
 * Internal Logging
 * ============================================================================ */
static void trident_log(const char *level, const char *format, ...) {
    va_list args;
    fprintf(stderr, "[TRIDENT:%s] ", level);
    va_start(args, format);
    vfprintf(stderr, format, args);
    va_end(args);
    fprintf(stderr, "\n");
}

/* ============================================================================
 * Trident Graph Operations
 * ============================================================================ */
TridentGraph* trident_graph_create(ResolutionStrategy strategy) {
    TridentGraph *graph = (TridentGraph*)calloc(1, sizeof(TridentGraph));
    if (!graph) {
        trident_log("ERROR", "Failed to allocate TridentGraph");
        return NULL;
    }
    
    graph->nodes = NULL;
    graph->node_count = 0;
    graph->node_capacity = 0;
    graph->x_root = NULL;
    graph->y_root = NULL;
    graph->z_root = NULL;
    graph->strategy = strategy;
    
    trident_log("INFO", "TridentGraph created (strategy: %s)", 
                trident_strategy_tostring(strategy));
    return graph;
}

void trident_graph_destroy(TridentGraph *graph) {
    if (!graph) return;
    
    /* Destroy all nodes */
    for (size_t i = 0; i < graph->node_count; i++) {
        trident_node_destroy(graph->nodes[i]);
    }
    
    free(graph->nodes);
    free(graph);
    
    trident_log("INFO", "TridentGraph destroyed");
}

TridentNode* trident_graph_add(TridentGraph *graph, const char *name, 
                                TridentNodeRole role, TridentPole pole) {
    if (!graph) return NULL;
    
    /* Expand capacity if needed */
    if (graph->node_count >= graph->node_capacity) {
        size_t new_capacity = graph->node_capacity == 0 ? 16 : graph->node_capacity * 2;
        TridentNode **new_nodes = realloc(graph->nodes, new_capacity * sizeof(TridentNode*));
        if (!new_nodes) {
            trident_log("ERROR", "Failed to expand node array");
            return NULL;
        }
        graph->nodes = new_nodes;
        graph->node_capacity = new_capacity;
    }
    
    /* Create and add node */
    TridentNode *node = trident_node_create(name, role, pole);
    if (!node) return NULL;
    
    /* Generate unique ID */
    snprintf(node->id, sizeof(node->id), "%s_%zu", name, graph->node_count);
    
    graph->nodes[graph->node_count++] = node;
    
    /* Set pole root if not already set */
    if (pole == TRIDENT_POLE_X && !graph->x_root) {
        graph->x_root = node;
    } else if (pole == TRIDENT_POLE_Y && !graph->y_root) {
        graph->y_root = node;
    } else if (pole == TRIDENT_POLE_Z && !graph->z_root) {
        graph->z_root = node;
    }
    
    trident_log("INFO", "Added node %s (role: %s, pole: %s)", 
                name, trident_role_tostring(role), rift_pole_tostring(pole));
    
    return node;
}

bool trident_graph_remove(TridentGraph *graph, TridentNode *node) {
    if (!graph || !node) return false;
    
    /* Find and remove node */
    for (size_t i = 0; i < graph->node_count; i++) {
        if (graph->nodes[i] == node) {
            trident_node_destroy(node);
            /* Shift remaining nodes */
            for (size_t j = i; j < graph->node_count - 1; j++) {
                graph->nodes[j] = graph->nodes[j + 1];
            }
            graph->node_count--;
            return true;
        }
    }
    
    return false;
}

TridentNode* trident_graph_find(TridentGraph *graph, const char *id) {
    if (!graph || !id) return NULL;
    
    for (size_t i = 0; i < graph->node_count; i++) {
        if (strcmp(graph->nodes[i]->id, id) == 0) {
            return graph->nodes[i];
        }
    }
    
    return NULL;
}

size_t trident_graph_size(const TridentGraph *graph) {
    return graph ? graph->node_count : 0;
}

/* ============================================================================
 * Trident Node Operations
 * ============================================================================ */
TridentNode* trident_node_create(const char *name, TridentNodeRole role, TridentPole pole) {
    TridentNode *node = (TridentNode*)calloc(1, sizeof(TridentNode));
    if (!node) {
        trident_log("ERROR", "Failed to allocate TridentNode");
        return NULL;
    }
    
    strncpy(node->name, name, sizeof(node->name) - 1);
    node->role = role;
    node->pole = pole;
    node->incoming[0] = NULL;
    node->incoming[1] = NULL;
    node->outgoing = NULL;
    node->is_bound = false;
    node->status = STATUS_UNBOUND;
    node->polarity = RIFT_POLARITY_EPSILON;
    node->confidence = 0.0;
    node->score.g_score = 0.0;
    node->score.h_score = 0.0;
    node->score.f_score = 0.0;
    node->score.confidence = 0.0;
    node->came_from = NULL;
    node->coordinate.x = 0.0;
    node->coordinate.y = 0.0;
    node->coordinate.z = 0.0;
    node->coordinate.confidence = 0.0;
    node->coordinate.polarity = RIFT_POLARITY_EPSILON;
    node->user_data = NULL;
    node->user_data_free = NULL;
    
    /* Initialize version */
    node->version.major = 0;
    node->version.major_state = SEMVER_STABLE;
    node->version.minor = 0;
    node->version.minor_state = SEMVER_STABLE;
    node->version.patch = 0;
    node->version.patch_state = SEMVER_STABLE;
    node->version.polarity = RIFT_POLARITY_POSITIVE;
    node->version.build = 0;
    
    return node;
}

void trident_node_destroy(TridentNode *node) {
    if (!node) return;
    
    if (node->user_data && node->user_data_free) {
        node->user_data_free(node->user_data);
    }
    
    free(node);
}

bool trident_node_connect(TridentNode *from, TridentNode *to, int incoming_slot) {
    if (!from || !to || incoming_slot < 0 || incoming_slot > 1) {
        return false;
    }
    
    to->incoming[incoming_slot] = from;
    from->outgoing = to;
    
    trident_log("INFO", "Connected %s -> %s (slot %d)", from->name, to->name, incoming_slot);
    return true;
}

bool trident_node_disconnect(TridentNode *node, int incoming_slot) {
    if (!node || incoming_slot < 0 || incoming_slot > 1) {
        return false;
    }
    
    if (node->incoming[incoming_slot]) {
        node->incoming[incoming_slot]->outgoing = NULL;
        node->incoming[incoming_slot] = NULL;
    }
    
    return true;
}

bool trident_node_is_consensus_ready(const TridentNode *node) {
    if (!node) return false;
    
    /* Need both incoming edges */
    if (!node->incoming[0] || !node->incoming[1]) {
        return false;
    }
    
    /* Check version match */
    if (rift_semver_compare(node->incoming[0]->version, node->incoming[1]->version) != 0) {
        return false;
    }
    
    /* Check polarity coherence */
    if (node->incoming[0]->polarity != node->incoming[1]->polarity) {
        return false;
    }
    
    return true;
}

/* ============================================================================
 * Consensus Matrix Operations
 * ============================================================================ */
ConsensusMatrix* trident_consensus_matrix_create(void) {
    ConsensusMatrix *matrix = (ConsensusMatrix*)calloc(1, sizeof(ConsensusMatrix));
    if (!matrix) return NULL;
    
    /* Initialize with epsilon values */
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            matrix->matrix[i][j] = 0.0;
            matrix->polarities[i][j] = RIFT_POLARITY_EPSILON;
            matrix->validated[i][j] = false;
        }
    }
    
    /* Diagonal is always 1.0 (self-consensus) */
    for (int i = 0; i < 3; i++) {
        matrix->matrix[i][i] = 1.0;
        matrix->polarities[i][i] = RIFT_POLARITY_POSITIVE;
        matrix->validated[i][i] = true;
    }
    
    return matrix;
}

void trident_consensus_matrix_destroy(ConsensusMatrix *matrix) {
    free(matrix);
}

bool trident_consensus_matrix_set(ConsensusMatrix *matrix, TridentPole a, TridentPole b, 
                                   double confidence, RiftPolarity polarity) {
    if (!matrix || confidence < 0.0 || confidence > 1.0) return false;
    
    int i = (int)a;
    int j = (int)b;
    
    matrix->matrix[i][j] = confidence;
    matrix->matrix[j][i] = confidence;  /* Symmetric */
    matrix->polarities[i][j] = polarity;
    matrix->polarities[j][i] = polarity;
    matrix->validated[i][j] = true;
    matrix->validated[j][i] = true;
    
    return true;
}

double trident_consensus_matrix_get(const ConsensusMatrix *matrix, TridentPole a, TridentPole b) {
    if (!matrix) return 0.0;
    
    return matrix->matrix[(int)a][(int)b];
}

bool trident_consensus_matrix_validate(ConsensusMatrix *matrix) {
    if (!matrix) return false;
    
    /* Check all off-diagonal entries are validated */
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (i != j && !matrix->validated[i][j]) {
                return false;
            }
        }
    }
    
    return true;
}

double trident_consensus_matrix_overall(const ConsensusMatrix *matrix) {
    if (!matrix) return 0.0;
    
    double sum = 0.0;
    int count = 0;
    
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (matrix->validated[i][j]) {
                sum += matrix->matrix[i][j];
                count++;
            }
        }
    }
    
    return count > 0 ? sum / count : 0.0;
}

/* ============================================================================
 * A* Pathfinding Resolution
 * ============================================================================ */
AStarScore trident_astar_score(double g, double h, double confidence) {
    AStarScore score;
    score.g_score = g;
    score.h_score = h;
    score.f_score = g + h;
    score.confidence = confidence;
    return score;
}

double trident_astar_heuristic(TridentNode *a, TridentNode *b) {
    if (!a || !b) return INFINITY;
    
    /* Euclidean distance in 3D space */
    double dx = a->coordinate.x - b->coordinate.x;
    double dy = a->coordinate.y - b->coordinate.y;
    double dz = a->coordinate.z - b->coordinate.z;
    
    return sqrt(dx*dx + dy*dy + dz*dz);
}

static TridentNode** reconstruct_path(TridentNode *goal, size_t *path_length) {
    /* Count path length */
    size_t len = 0;
    TridentNode *current = goal;
    while (current) {
        len++;
        current = current->came_from;
    }
    
    /* Allocate path array */
    TridentNode **path = malloc(len * sizeof(TridentNode*));
    if (!path) return NULL;
    
    /* Fill path in reverse */
    current = goal;
    for (size_t i = 0; i < len; i++) {
        path[len - 1 - i] = current;
        current = current->came_from;
    }
    
    *path_length = len;
    return path;
}

ResolutionResult trident_resolve(TridentGraph *graph, TridentNode *start, TridentNode *goal) {
    ResolutionResult result = {0};
    result.status = STATUS_UNBOUND;
    result.total_confidence = 0.0;
    result.iterations = 0;
    
    if (!graph || !start || !goal) {
        strcpy(result.error_message, "Invalid parameters");
        return result;
    }
    
    /* Simple A* implementation would go here */
    /* For now, just check direct connection */
    
    if (start->outgoing == goal) {
        result.status = STATUS_RESOLVED;
        result.path = malloc(sizeof(TridentNode*));
        result.path[0] = goal;
        result.path_length = 1;
        result.total_confidence = 1.0;
        strcpy(result.error_message, "Direct connection found");
    } else {
        strcpy(result.error_message, "No path found");
    }
    
    return result;
}

void trident_resolution_free(ResolutionResult *result) {
    if (!result) return;
    
    if (result->path) {
        free(result->path);
        result->path = NULL;
    }
    result->path_length = 0;
}

/* ============================================================================
 * Three-Pole Consensus
 * ============================================================================ */
ThreePoleConsensus trident_three_pole_check(TridentGraph *graph) {
    ThreePoleConsensus consensus = {0};
    consensus.x_valid = false;
    consensus.y_valid = false;
    consensus.z_valid = false;
    consensus.overall_confidence = 0.0;
    
    if (!graph) return consensus;
    
    consensus.x_node = graph->x_root;
    consensus.y_node = graph->y_root;
    consensus.z_node = graph->z_root;
    
    if (consensus.x_node) {
        consensus.x_valid = trident_node_is_consensus_ready(consensus.x_node);
    }
    if (consensus.y_node) {
        consensus.y_valid = trident_node_is_consensus_ready(consensus.y_node);
    }
    if (consensus.z_node) {
        consensus.z_valid = trident_node_is_consensus_ready(consensus.z_node);
    }
    
    /* Calculate overall confidence */
    int valid_count = (consensus.x_valid ? 1 : 0) + 
                      (consensus.y_valid ? 1 : 0) + 
                      (consensus.z_valid ? 1 : 0);
    consensus.overall_confidence = valid_count / 3.0;
    
    return consensus;
}

bool trident_three_pole_bind(ThreePoleConsensus *consensus) {
    if (!consensus) return false;
    
    bool success = true;
    
    if (consensus->x_node && consensus->x_valid) {
        consensus->x_node->is_bound = true;
        consensus->x_node->status = STATUS_BOUND;
    } else {
        success = false;
    }
    
    if (consensus->y_node && consensus->y_valid) {
        consensus->y_node->is_bound = true;
        consensus->y_node->status = STATUS_BOUND;
    } else {
        success = false;
    }
    
    if (consensus->z_node && consensus->z_valid) {
        consensus->z_node->is_bound = true;
        consensus->z_node->status = STATUS_BOUND;
    } else {
        success = false;
    }
    
    return success;
}

bool trident_three_pole_sync(ThreePoleConsensus *consensus) {
    if (!consensus) return false;
    
    /* Sync versions across all poles */
    RiftVersion sync_version = {0};
    
    if (consensus->x_node) {
        sync_version = consensus->x_node->version;
    } else if (consensus->y_node) {
        sync_version = consensus->y_node->version;
    } else if (consensus->z_node) {
        sync_version = consensus->z_node->version;
    }
    
    if (consensus->x_node) consensus->x_node->version = sync_version;
    if (consensus->y_node) consensus->y_node->version = sync_version;
    if (consensus->z_node) consensus->z_node->version = sync_version;
    
    return true;
}

/* ============================================================================
 * Utility Functions
 * ============================================================================ */
const char* trident_role_tostring(TridentNodeRole role) {
    switch (role) {
        case NODE_ROLE_LOCAL: return "LOCAL";
        case NODE_ROLE_RUNTIME: return "RUNTIME";
        case NODE_ROLE_REMOTE: return "REMOTE";
        case NODE_ROLE_MIRROR: return "MIRROR";
        case NODE_ROLE_ARCHIVE: return "ARCHIVE";
        default: return "UNKNOWN";
    }
}

const char* trident_strategy_tostring(ResolutionStrategy strategy) {
    switch (strategy) {
        case STRATEGY_GREEDY: return "GREEDY";
        case STRATEGY_CONSERVATIVE: return "CONSERVATIVE";
        case STRATEGY_HYBRID: return "HYBRID";
        case STRATEGY_A_STAR: return "A_STAR";
        default: return "UNKNOWN";
    }
}

const char* trident_status_tostring(ResolutionStatus status) {
    switch (status) {
        case STATUS_UNBOUND: return "UNBOUND";
        case STATUS_BOUND: return "BOUND";
        case STATUS_UNBOUND_FAULT: return "UNBOUND_FAULT";
        case STATUS_RESOLVING: return "RESOLVING";
        case STATUS_RESOLVED: return "RESOLVED";
        case STATUS_CONFLICT: return "CONFLICT";
        default: return "UNKNOWN";
    }
}

void trident_log_node(const TridentNode *node) {
    if (!node) return;
    
    trident_log("INFO", "Node: %s (id: %s)", node->name, node->id);
    trident_log("INFO", "  Role: %s, Pole: %s", 
                trident_role_tostring(node->role), rift_pole_tostring(node->pole));
    trident_log("INFO", "  Bound: %s, Status: %s", 
                node->is_bound ? "true" : "false", 
                trident_status_tostring(node->status));
    trident_log("INFO", "  Polarity: %s, Confidence: %.2f",
                rift_polarity_tostring(node->polarity), node->confidence);
}

void trident_log_graph(const TridentGraph *graph) {
    if (!graph) return;
    
    trident_log("INFO", "TridentGraph: %zu nodes", graph->node_count);
    trident_log("INFO", "  Strategy: %s", trident_strategy_tostring(graph->strategy));
    trident_log("INFO", "  X root: %s", graph->x_root ? graph->x_root->name : "(none)");
    trident_log("INFO", "  Y root: %s", graph->y_root ? graph->y_root->name : "(none)");
    trident_log("INFO", "  Z root: %s", graph->z_root ? graph->z_root->name : "(none)");
}
