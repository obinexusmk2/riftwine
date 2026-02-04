/**
 * @file test_rift.c
 * @brief RIFT Trident Test Suite
 */

#include <rift/rift.h>
#include <rift/trident.h>
#include <rift/tomography.h>

#include <stdio.h>
#include <assert.h>
#include <string.h>
#include <math.h>

#define TEST_ASSERT(cond, msg) do { \
    if (!(cond)) { \
        fprintf(stderr, "FAIL: %s\n", msg); \
        return 1; \
    } \
    printf("PASS: %s\n", msg); \
} while(0)

/* ============================================================================
 * Test: Obi (Heart/Soul) Operations
 * ============================================================================ */
int test_obi(void) {
    printf("\n=== Test: Obi Operations ===\n");
    
    RiftObi *obi = rift_obi_create();
    TEST_ASSERT(obi != NULL, "Obi created successfully");
    
    int heartbeat = rift_obi_heartbeat(obi);
    TEST_ASSERT(heartbeat >= 0 && heartbeat <= 100, "Heartbeat in valid range");
    
    rift_obi_destroy(obi);
    printf("PASS: Obi destroyed\n");
    
    return 0;
}

/* ============================================================================
 * Test: SemVerX Parsing
 * ============================================================================ */
int test_semver(void) {
    printf("\n=== Test: SemVerX Parsing ===\n");
    
    RiftVersion v1 = rift_semver_parse("1.stable.2.beta.3.stable");
    TEST_ASSERT(v1.major == 1, "Major version parsed");
    TEST_ASSERT(v1.major_state == SEMVER_STABLE, "Major state parsed");
    TEST_ASSERT(v1.minor == 2, "Minor version parsed");
    TEST_ASSERT(v1.minor_state == SEMVER_BETA, "Minor state parsed");
    TEST_ASSERT(v1.patch == 3, "Patch version parsed");
    TEST_ASSERT(v1.patch_state == SEMVER_STABLE, "Patch state parsed");
    
    RiftVersion v2 = rift_semver_parse("1.stable.2.beta.3.stable");
    TEST_ASSERT(rift_semver_compare(v1, v2) == 0, "Equal versions compare equal");
    
    RiftVersion v3 = rift_semver_parse("2.stable.0.stable.0.stable");
    TEST_ASSERT(rift_semver_compare(v1, v3) < 0, "v1 < v3");
    
    TEST_ASSERT(rift_semver_compatible(v1, v2), "Compatible versions");
    TEST_ASSERT(!rift_semver_compatible(v1, v3), "Incompatible versions");
    
    return 0;
}

/* ============================================================================
 * Test: Trident Graph
 * ============================================================================ */
int test_trident_graph(void) {
    printf("\n=== Test: Trident Graph ===\n");
    
    TridentGraph *graph = trident_graph_create(STRATEGY_HYBRID);
    TEST_ASSERT(graph != NULL, "Graph created");
    
    /* Add nodes */
    TridentNode *x = trident_graph_add(graph, "x_node", NODE_ROLE_LOCAL, TRIDENT_POLE_X);
    TridentNode *y = trident_graph_add(graph, "y_node", NODE_ROLE_RUNTIME, TRIDENT_POLE_Y);
    TridentNode *z = trident_graph_add(graph, "z_node", NODE_ROLE_REMOTE, TRIDENT_POLE_Z);
    
    TEST_ASSERT(x != NULL, "X node created");
    TEST_ASSERT(y != NULL, "Y node created");
    TEST_ASSERT(z != NULL, "Z node created");
    TEST_ASSERT(trident_graph_size(graph) == 3, "Graph has 3 nodes");
    
    /* Set versions */
    RiftVersion v = rift_semver_parse("1.stable.0.stable.0.stable");
    x->version = v;
    y->version = v;
    z->version = v;
    
    /* Connect nodes */
    TEST_ASSERT(trident_node_connect(x, y, 0), "X connected to Y (slot 0)");
    TEST_ASSERT(trident_node_connect(z, y, 1), "Z connected to Y (slot 1)");
    
    /* Check consensus ready */
    TEST_ASSERT(trident_node_is_consensus_ready(y), "Y node is consensus ready");
    
    /* Check three-pole consensus */
    ThreePoleConsensus consensus = trident_three_pole_check(graph);
    TEST_ASSERT(consensus.x_valid, "X pole valid");
    TEST_ASSERT(consensus.y_valid, "Y pole valid");
    TEST_ASSERT(consensus.z_valid, "Z pole valid");
    TEST_ASSERT(fabs(consensus.overall_confidence - 1.0) < 0.001, "100% confidence");
    
    /* Bind consensus */
    TEST_ASSERT(trident_three_pole_bind(&consensus), "Consensus bound");
    
    trident_graph_destroy(graph);
    printf("PASS: Graph destroyed\n");
    
    return 0;
}

/* ============================================================================
 * Test: Tomography
 * ============================================================================ */
int test_tomography(void) {
    printf("\n=== Test: Tomography ===\n");
    
    TomoVolume *volume = tomo_volume_create(16, 16, 16, 1.0);
    TEST_ASSERT(volume != NULL, "Volume created");
    TEST_ASSERT(volume->width == 16, "Width correct");
    TEST_ASSERT(volume->height == 16, "Height correct");
    TEST_ASSERT(volume->depth == 16, "Depth correct");
    
    /* Set some voxels */
    TomoVoxel voxel = {0};
    voxel.x = 5.0;
    voxel.y = 5.0;
    voxel.z = 5.0;
    voxel.density = 0.5;
    voxel.occupied = true;
    voxel.polarity = RIFT_POLARITY_POSITIVE;
    
    TEST_ASSERT(tomo_volume_set(volume, 5, 5, 5, voxel), "Voxel set");
    
    /* Check occupied count */
    TEST_ASSERT(tomo_volume_occupied_count(volume) == 1, "One occupied voxel");
    
    /* Test coordinate transformations */
    TomoPolar polar = tomo_cartesian_to_polar(1.0, 1.0, 1.0);
    TEST_ASSERT(polar.r > 0, "Polar radius positive");
    
    RiftCoordinate cart = tomo_polar_to_cartesian(polar);
    TEST_ASSERT(fabs(cart.x - 1.0) < 0.001, "Cartesian X restored");
    
    /* Test rotation */
    RiftCoordinate point = {1.0, 0.0, 0.0, 1.0, RIFT_POLARITY_POSITIVE};
    RiftCoordinate rotated = tomo_rotate_90_z(&point);
    TEST_ASSERT(fabs(rotated.x - 0.0) < 0.001, "Rotated X is 0");
    TEST_ASSERT(fabs(rotated.y - 1.0) < 0.001, "Rotated Y is 1");
    
    /* Test physics calculations */
    double work = tomo_calculate_work(10.0, 5.0, 0.0);
    TEST_ASSERT(fabs(work - 50.0) < 0.001, "Work calculation correct");
    
    double halfway = tomo_calculate_halfway_point(0.0, 10.0);
    TEST_ASSERT(fabs(halfway - 5.0) < 0.001, "Halfway point correct");
    
    tomo_volume_destroy(volume);
    printf("PASS: Volume destroyed\n");
    
    return 0;
}

/* ============================================================================
 * Test: Dynamic Module Loading
 * ============================================================================ */
int test_module_loading(void) {
    printf("\n=== Test: Dynamic Module Loading ===\n");
    
    /* This test would require a test module to load */
    /* For now, just test that the API is available */
    
    const char* ext = rift_module_extension();
    TEST_ASSERT(ext != NULL, "Module extension available");
    printf("  Module extension: %s\n", ext);
    
    char path[512];
    rift_module_build_path("test", path, sizeof(path));
    TEST_ASSERT(strlen(path) > 0, "Module path built");
    printf("  Built path: %s\n", path);
    
    return 0;
}

/* ============================================================================
 * Test: Consensus Matrix
 * ============================================================================ */
int test_consensus_matrix(void) {
    printf("\n=== Test: Consensus Matrix ===\n");
    
    ConsensusMatrix *matrix = trident_consensus_matrix_create();
    TEST_ASSERT(matrix != NULL, "Matrix created");
    
    /* Diagonal should be 1.0 */
    TEST_ASSERT(fabs(matrix->matrix[0][0] - 1.0) < 0.001, "X-X diagonal is 1.0");
    TEST_ASSERT(fabs(matrix->matrix[1][1] - 1.0) < 0.001, "Y-Y diagonal is 1.0");
    TEST_ASSERT(fabs(matrix->matrix[2][2] - 1.0) < 0.001, "Z-Z diagonal is 1.0");
    
    /* Set cross-pole consensus */
    TEST_ASSERT(trident_consensus_matrix_set(matrix, TRIDENT_POLE_X, TRIDENT_POLE_Y, 0.9, RIFT_POLARITY_POSITIVE), 
                "X-Y consensus set");
    
    double xy = trident_consensus_matrix_get(matrix, TRIDENT_POLE_X, TRIDENT_POLE_Y);
    TEST_ASSERT(fabs(xy - 0.9) < 0.001, "X-Y consensus retrieved");
    
    /* Should be symmetric */
    double yx = trident_consensus_matrix_get(matrix, TRIDENT_POLE_Y, TRIDENT_POLE_X);
    TEST_ASSERT(fabs(yx - 0.9) < 0.001, "Y-X consensus symmetric");
    
    trident_consensus_matrix_destroy(matrix);
    printf("PASS: Matrix destroyed\n");
    
    return 0;
}

/* ============================================================================
 * Main Test Runner
 * ============================================================================ */
int main(void) {
    printf("╔══════════════════════════════════════════════════════════════╗\n");
    printf("║           RIFT Trident Test Suite                            ║\n");
    printf("║           Rift is a Flexible Translator                      ║\n");
    printf("╚══════════════════════════════════════════════════════════════╝\n");
    
    int failures = 0;
    
    failures += test_obi();
    failures += test_semver();
    failures += test_trident_graph();
    failures += test_tomography();
    failures += test_module_loading();
    failures += test_consensus_matrix();
    
    printf("\n╔══════════════════════════════════════════════════════════════╗\n");
    if (failures == 0) {
        printf("║           ALL TESTS PASSED                                   ║\n");
    } else {
        printf("║           %d TEST(S) FAILED                                  ║\n", failures);
    }
    printf("╚══════════════════════════════════════════════════════════════╝\n");
    
    return failures;
}
