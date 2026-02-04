/**
 * @file rift.h
 * @brief RIFT Core Header - Trident Consensus Symbolic Interpreter
 * @author Nnamdi Michael Okpala (OBINexus)
 * @license OBINexus NT License v1.0
 * 
 * RIFT: Rift is a Flexible Translator
 * Tomography-based dependency resolution with three-pole consensus
 */

#ifndef RIFT_H
#define RIFT_H

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ============================================================================
 * Version & API Constants
 * ============================================================================ */
#define RIFT_VERSION_MAJOR 1
#define RIFT_VERSION_MINOR 0
#define RIFT_VERSION_PATCH 0
#define RIFT_API_VERSION "1.0.0-trident"

/* ============================================================================
 * Polarity System (MMUKO Spirit: Good/Evil/Nil Duality)
 * ============================================================================ */
typedef enum {
    RIFT_POLARITY_POSITIVE = '+',   /* Yes/Consent/Upload */
    RIFT_POLARITY_NEGATIVE = '-',   /* No/Refuse/Download */
    RIFT_POLARITY_EPSILON  = '0',   /* Maybe/Unsure/Nil */
    RIFT_POLARITY_UNBOUND  = '?'    /* Uninitialized */
} RiftPolarity;

/* ============================================================================
 * Trident Pole System (X, Y, Z axes)
 * ============================================================================ */
typedef enum {
    TRIDENT_POLE_X = 0,     /* Upload/Local (Input) */
    TRIDENT_POLE_Y = 1,     /* Runtime/Process (Transform) */
    TRIDENT_POLE_Z = 2      /* Backup/Remote (Output) */
} TridentPole;

/* ============================================================================
 * SemVerX State (Constitutional Framework)
 * ============================================================================ */
typedef enum {
    SEMVER_LEGACY = 0,
    SEMVER_EXPERIMENTAL = 1,
    SEMVER_BETA = 2,
    SEMVER_STABLE = 3,
    SEMVER_LTS = 4
} SemVerState;

/* ============================================================================
 * RIFT Version Structure (SemVerX)
 * ============================================================================ */
typedef struct {
    uint32_t major;
    SemVerState major_state;
    uint32_t minor;
    SemVerState minor_state;
    uint32_t patch;
    SemVerState patch_state;
    RiftPolarity polarity;
    uint32_t build;         /* Build metadata */
} RiftVersion;

/* ============================================================================
 * Symbolic Expression (Token for parsing)
 * ============================================================================ */
typedef enum {
    TOKEN_NIL = 0,
    TOKEN_IDENTIFIER,
    TOKEN_KEYWORD,
    TOKEN_OPERATOR,
    TOKEN_LITERAL,
    TOKEN_SEPARATOR,
    TOKEN_EOF
} TokenType;

typedef struct {
    TokenType type;
    char *value;
    size_t len;
    uint32_t line;
    uint32_t col;
    RiftPolarity polarity;
} RiftToken;

/* ============================================================================
 * Symbolic Expression Tree (AST Node)
 * ============================================================================ */
typedef struct RiftASTNode {
    TokenType type;
    char *value;
    struct RiftASTNode **children;
    size_t child_count;
    size_t child_capacity;
    RiftPolarity polarity;
} RiftASTNode;

/* ============================================================================
 * Eze Node (Power/Leader - Trident Topology)
 * 2 incoming edges + 1 outgoing = Trident structure
 * ============================================================================ */
typedef struct RiftEzeNode {
    char name[256];
    RiftVersion version;
    struct RiftEzeNode *incoming[2];  /* 2-of-2 consensus required */
    struct RiftEzeNode *outgoing;     /* 1 propagation */
    bool is_bound;
    RiftPolarity polarity;
    TridentPole pole;                 /* X, Y, or Z pole */
    void *data;                       /* User data pointer */
    size_t data_size;
} RiftEzeNode;

/* ============================================================================
 * Uche Structure (Knowledge/Wisdom Pointer)
 * ============================================================================ */
typedef struct {
    void *data;
    size_t size;
    RiftPolarity polarity;
    char context[128];      /* Context identifier */
} RiftUche;

/* ============================================================================
 * Obi Structure (Heart/Soul - Central Coordinator)
 * ============================================================================ */
typedef struct {
    RiftEzeNode *root;
    RiftUche *knowledge_base;
    RiftPolarity heartbeat;
    uint32_t node_count;
    void *registry;         /* Opaque registry pointer */
} RiftObi;

/* ============================================================================
 * Tomography Grid (Spatial Resolution)
 * ============================================================================ */
typedef struct {
    double x;           /* X coordinate (Upload/Local) */
    double y;           /* Y coordinate (Runtime) */
    double z;           /* Z coordinate (Backup/Remote) */
    double confidence;  /* 0.0 to 1.0 */
    RiftPolarity polarity;
} RiftCoordinate;

typedef struct {
    RiftCoordinate *points;
    size_t count;
    size_t capacity;
    double resolution;  /* Grid resolution */
} RiftTomographyGrid;

/* ============================================================================
 * Consensus Result
 * ============================================================================ */
typedef enum {
    CONSENSUS_UNBOUND = 0,
    CONSENSUS_BOUND = 1,
    CONSENSUS_FAULT = 2,
    CONSENSUS_PENDING = 3
} ConsensusStatus;

typedef struct {
    ConsensusStatus status;
    RiftEzeNode *node;
    char message[512];
    double confidence;
} ConsensusResult;

/* ============================================================================
 * Dynamic Loading Handle (for .so/.dll)
 * ============================================================================ */
typedef struct {
    void *handle;           /* OS-specific handle */
    char path[512];
    bool is_loaded;
    RiftPolarity polarity;
} RiftModule;

/* ============================================================================
 * Core API Functions
 * ============================================================================ */

/* Obi (Heart/Soul) Operations */
RiftObi* rift_obi_create(void);
void rift_obi_destroy(RiftObi *obi);
int rift_obi_heartbeat(RiftObi *obi);

/* Eze (Power/Leader) Node Operations */
RiftEzeNode* rift_eze_create(const char *name, RiftVersion version, TridentPole pole);
void rift_eze_destroy(RiftEzeNode *node);
bool rift_eze_connect(RiftEzeNode *target, RiftEzeNode *source, int incoming_idx);
bool rift_eze_consensus(RiftEzeNode *node);
bool rift_eze_bind(RiftEzeNode *node);
ConsensusResult rift_eze_resolve(RiftEzeNode *node);

/* Uche (Knowledge) Operations */
RiftUche* rift_uche_create(void *data, size_t size, RiftPolarity polarity);
void rift_uche_destroy(RiftUche *uche);
bool rift_uche_update(RiftUche *uche, void *data, size_t size);

/* SemVerX Operations */
RiftVersion rift_semver_parse(const char *version_string);
int rift_semver_compare(RiftVersion a, RiftVersion b);
char* rift_semver_tostring(RiftVersion version, char *buffer, size_t buflen);
bool rift_semver_compatible(RiftVersion a, RiftVersion b);

/* Symbolic Expression Operations */
RiftToken* rift_tokenize(const char *input, size_t *token_count);
void rift_tokens_free(RiftToken *tokens, size_t count);
RiftASTNode* rift_parse(const char *input);
void rift_ast_destroy(RiftASTNode *node);

/* Tomography Operations */
RiftTomographyGrid* rift_tomo_create(double resolution);
void rift_tomo_destroy(RiftTomographyGrid *grid);
bool rift_tomo_add_point(RiftTomographyGrid *grid, RiftCoordinate point);
RiftCoordinate* rift_tomo_probe(RiftTomographyGrid *grid, double x, double y, double z);
double rift_tomo_entropy(RiftTomographyGrid *grid);

/* Dynamic Loading (Cross-platform .so/.dll) */
RiftModule* rift_module_load(const char *path);
void* rift_module_symbol(RiftModule *module, const char *symbol_name);
bool rift_module_unload(RiftModule *module);
const char* rift_module_error(void);

/* Trident Consensus (Three-pole resolution) */
ConsensusResult rift_trident_resolve(RiftEzeNode *x_node, RiftEzeNode *y_node, RiftEzeNode *z_node);
bool rift_trident_validate(RiftEzeNode *node);
RiftEzeNode* rift_trident_find_conflict(RiftEzeNode *node);

/* Utility Functions */
const char* rift_polarity_tostring(RiftPolarity p);
const char* rift_pole_tostring(TridentPole pole);
const char* rift_consensus_tostring(ConsensusStatus status);
void rift_log(const char *level, const char *format, ...);

/* ============================================================================
 * Platform Detection Macros
 * ============================================================================ */
#if defined(_WIN32) || defined(_WIN64)
    #define RIFT_PLATFORM_WINDOWS
    #define RIFT_API __declspec(dllexport)
#elif defined(__APPLE__)
    #define RIFT_PLATFORM_MACOS
    #define RIFT_API __attribute__((visibility("default")))
#elif defined(__linux__)
    #define RIFT_PLATFORM_LINUX
    #define RIFT_API __attribute__((visibility("default")))
#elif defined(__unix__)
    #define RIFT_PLATFORM_UNIX
    #define RIFT_API __attribute__((visibility("default")))
#else
    #define RIFT_PLATFORM_UNKNOWN
    #define RIFT_API
#endif

#ifdef __cplusplus
}
#endif

#endif /* RIFT_H */
