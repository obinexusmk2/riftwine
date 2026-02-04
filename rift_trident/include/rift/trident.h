/**
 * @file trident.h
 * @brief Trident Three-Pole Consensus System
 * @author Nnamdi Michael Okpala (OBINexus)
 * 
 * Trident: X (Upload/Local), Y (Runtime), Z (Backup/Remote)
 * Three-pole consensus for dependency resolution
 */

#ifndef TRIDENT_H
#define TRIDENT_H

#include "rift.h"

#ifdef __cplusplus
extern "C" {
#endif

/* ============================================================================
 * Trident Configuration
 * ============================================================================ */
#define TRIDENT_MAX_POLES 3
#define TRIDENT_CONSENSUS_THRESHOLD 0.85  /* 85% confidence required */
#define TRIDENT_MAX_DEPTH 64

/* ============================================================================
 * Node Role in Trident Topology
 * ============================================================================ */
typedef enum {
    NODE_ROLE_LOCAL = 0,        /* X pole: Local/Upload node */
    NODE_ROLE_RUNTIME = 1,      /* Y pole: Runtime/Process node */
    NODE_ROLE_REMOTE = 2,       /* Z pole: Remote/Backup node */
    NODE_ROLE_MIRROR = 3,       /* Mirror node (replica) */
    NODE_ROLE_ARCHIVE = 4       /* Archive node (cold storage) */
} TridentNodeRole;

/* ============================================================================
 * Resolution Strategy
 * ============================================================================ */
typedef enum {
    STRATEGY_GREEDY = 0,        /* Fastest path */
    STRATEGY_CONSERVATIVE = 1,  /* Safest path */
    STRATEGY_HYBRID = 2,        /* Balanced (default) */
    STRATEGY_A_STAR = 3         /* A* optimal pathfinding */
} ResolutionStrategy;

/* ============================================================================
 * Resolution Status
 * ============================================================================ */
typedef enum {
    STATUS_UNBOUND = 0,
    STATUS_BOUND = 1,
    STATUS_UNBOUND_FAULT = 2,
    STATUS_RESOLVING = 3,
    STATUS_RESOLVED = 4,
    STATUS_CONFLICT = 5
} ResolutionStatus;

/* ============================================================================
 * A* Scoring for Pathfinding
 * ============================================================================ */
typedef struct {
    double g_score;         /* Cost from start */
    double h_score;         /* Heuristic to goal */
    double f_score;         /* Total cost (g + h) */
    double confidence;      /* Path confidence */
} AStarScore;

/* ============================================================================
 * Trident Node Structure
 * ============================================================================ */
typedef struct TridentNode {
    char id[64];                    /* Unique identifier */
    char name[256];                 /* Human-readable name */
    TridentNodeRole role;           /* Node role */
    TridentPole pole;               /* X, Y, or Z pole */
    RiftVersion version;            /* SemVerX version */
    
    /* Trident topology: 2 incoming, 1 outgoing */
    struct TridentNode *incoming[2];
    struct TridentNode *outgoing;
    
    /* Consensus state */
    bool is_bound;
    ResolutionStatus status;
    RiftPolarity polarity;
    double confidence;
    
    /* A* pathfinding */
    AStarScore score;
    struct TridentNode *came_from;
    
    /* Tomography coordinates */
    RiftCoordinate coordinate;
    
    /* User data */
    void *user_data;
    void (*user_data_free)(void *);
} TridentNode;

/* ============================================================================
 * Trident Graph
 * ============================================================================ */
typedef struct {
    TridentNode **nodes;
    size_t node_count;
    size_t node_capacity;
    
    /* Pole-specific roots */
    TridentNode *x_root;    /* Local/Upload root */
    TridentNode *y_root;    /* Runtime root */
    TridentNode *z_root;    /* Remote/Backup root */
    
    ResolutionStrategy strategy;
} TridentGraph;

/* ============================================================================
 * Resolution Result
 * ============================================================================ */
typedef struct {
    ResolutionStatus status;
    TridentNode **path;
    size_t path_length;
    double total_confidence;
    char error_message[512];
    uint32_t iterations;
} ResolutionResult;

/* ============================================================================
 * Consensus Matrix (3x3 for X, Y, Z poles)
 * ============================================================================ */
typedef struct {
    /* Matrix[X][Y] = consensus between X and Y poles */
    double matrix[3][3];
    RiftPolarity polarities[3][3];
    bool validated[3][3];
} ConsensusMatrix;

/* ============================================================================
 * Trident Graph Operations
 * ============================================================================ */
TridentGraph* trident_graph_create(ResolutionStrategy strategy);
void trident_graph_destroy(TridentGraph *graph);
TridentNode* trident_graph_add(TridentGraph *graph, const char *name, 
                                TridentNodeRole role, TridentPole pole);
bool trident_graph_remove(TridentGraph *graph, TridentNode *node);
TridentNode* trident_graph_find(TridentGraph *graph, const char *id);
size_t trident_graph_size(const TridentGraph *graph);

/* ============================================================================
 * Trident Node Operations
 * ============================================================================ */
TridentNode* trident_node_create(const char *name, TridentNodeRole role, TridentPole pole);
void trident_node_destroy(TridentNode *node);
bool trident_node_connect(TridentNode *from, TridentNode *to, int incoming_slot);
bool trident_node_disconnect(TridentNode *node, int incoming_slot);
bool trident_node_is_consensus_ready(const TridentNode *node);

/* ============================================================================
 * Consensus Operations
 * ============================================================================ */
ConsensusMatrix* trident_consensus_matrix_create(void);
void trident_consensus_matrix_destroy(ConsensusMatrix *matrix);
bool trident_consensus_matrix_set(ConsensusMatrix *matrix, TridentPole a, TridentPole b, 
                                   double confidence, RiftPolarity polarity);
double trident_consensus_matrix_get(const ConsensusMatrix *matrix, TridentPole a, TridentPole b);
bool trident_consensus_matrix_validate(ConsensusMatrix *matrix);
double trident_consensus_matrix_overall(const ConsensusMatrix *matrix);

/* ============================================================================
 * Resolution Operations (A* Pathfinding)
 * ============================================================================ */
ResolutionResult trident_resolve(TridentGraph *graph, TridentNode *start, TridentNode *goal);
ResolutionResult trident_resolve_poles(TridentGraph *graph, TridentPole from, TridentPole to);
ResolutionResult trident_resolve_three_pole(TridentGraph *graph);
void trident_resolution_free(ResolutionResult *result);

/* A* Scoring */
AStarScore trident_astar_score(double g, double h, double confidence);
double trident_astar_heuristic(TridentNode *a, TridentNode *b);

/* ============================================================================
 * Three-Pole Consensus (X, Y, Z)
 * ============================================================================ */
typedef struct {
    TridentNode *x_node;        /* Local/Upload */
    TridentNode *y_node;        /* Runtime */
    TridentNode *z_node;        /* Remote/Backup */
    bool x_valid;
    bool y_valid;
    bool z_valid;
    double overall_confidence;
} ThreePoleConsensus;

ThreePoleConsensus trident_three_pole_check(TridentGraph *graph);
bool trident_three_pole_bind(ThreePoleConsensus *consensus);
bool trident_three_pole_sync(ThreePoleConsensus *consensus);

/* ============================================================================
 * Symbolic Interpretation
 * ============================================================================ */
typedef struct {
    char symbol[64];
    RiftPolarity polarity;
    TridentPole pole;
    double weight;
} SymbolicToken;

SymbolicToken* trident_symbolic_tokenize(const char *expression, size_t *count);
TridentNode* trident_symbolic_resolve(TridentGraph *graph, const char *expression);
RiftPolarity trident_symbolic_evaluate(const char *expression);

/* ============================================================================
 * Tomography Integration
 * ============================================================================ */
bool trident_tomo_map_node(TridentNode *node, double x, double y, double z);
RiftCoordinate* trident_tomo_find_nearest(TridentGraph *graph, double x, double y, double z);
double trident_tomo_calculate_entropy(TridentGraph *graph);

/* ============================================================================
 * Utility Functions
 * ============================================================================ */
const char* trident_role_tostring(TridentNodeRole role);
const char* trident_strategy_tostring(ResolutionStrategy strategy);
const char* trident_status_tostring(ResolutionStatus status);
void trident_log_node(const TridentNode *node);
void trident_log_graph(const TridentGraph *graph);

#ifdef __cplusplus
}
#endif

#endif /* TRIDENT_H */
