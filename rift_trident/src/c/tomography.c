/**
 * @file tomography.c
 * @brief RIFT Tomography - Spatial Dependency Resolution Implementation
 */

#include <rift/tomography.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <math.h>

/* ============================================================================
 * Volume Operations
 * ============================================================================ */
TomoVolume* tomo_volume_create(size_t width, size_t height, size_t depth, double resolution) {
    if (width > TOMO_MAX_GRID_SIZE || height > TOMO_MAX_GRID_SIZE || depth > TOMO_MAX_GRID_SIZE) {
        return NULL;
    }
    
    TomoVolume *volume = (TomoVolume*)malloc(sizeof(TomoVolume));
    if (!volume) return NULL;
    
    volume->width = width;
    volume->height = height;
    volume->depth = depth;
    volume->resolution = resolution;
    
    /* Allocate 3D array */
    volume->voxels = (TomoVoxel***)malloc(depth * sizeof(TomoVoxel**));
    if (!volume->voxels) {
        free(volume);
        return NULL;
    }
    
    for (size_t z = 0; z < depth; z++) {
        volume->voxels[z] = (TomoVoxel**)malloc(height * sizeof(TomoVoxel*));
        if (!volume->voxels[z]) {
            /* Cleanup */
            for (size_t i = 0; i < z; i++) {
                free(volume->voxels[i]);
            }
            free(volume->voxels);
            free(volume);
            return NULL;
        }
        
        for (size_t y = 0; y < height; y++) {
            volume->voxels[z][y] = (TomoVoxel*)malloc(width * sizeof(TomoVoxel));
            if (!volume->voxels[z][y]) {
                /* Cleanup */
                for (size_t j = 0; j < y; j++) {
                    free(volume->voxels[z][j]);
                }
                for (size_t i = 0; i < z; i++) {
                    for (size_t j = 0; j < height; j++) {
                        free(volume->voxels[i][j]);
                    }
                    free(volume->voxels[i]);
                }
                free(volume->voxels);
                free(volume);
                return NULL;
            }
            
            /* Initialize voxels */
            for (size_t x = 0; x < width; x++) {
                TomoVoxel *v = &volume->voxels[z][y][x];
                v->x = x * resolution;
                v->y = y * resolution;
                v->z = z * resolution;
                v->density = 0.0;
                v->entropy = 0.0;
                v->polarity = RIFT_POLARITY_EPSILON;
                v->occupied = false;
                v->data = NULL;
            }
        }
    }
    
    /* Set bounds */
    volume->bounds[0] = 0.0;
    volume->bounds[1] = width * resolution;
    volume->bounds[2] = 0.0;
    volume->bounds[3] = height * resolution;
    volume->bounds[4] = 0.0;
    volume->bounds[5] = depth * resolution;
    
    return volume;
}

void tomo_volume_destroy(TomoVolume *volume) {
    if (!volume) return;
    
    for (size_t z = 0; z < volume->depth; z++) {
        for (size_t y = 0; y < volume->height; y++) {
            free(volume->voxels[z][y]);
        }
        free(volume->voxels[z]);
    }
    free(volume->voxels);
    free(volume);
}

TomoVoxel* tomo_volume_get(TomoVolume *volume, size_t x, size_t y, size_t z) {
    if (!volume || x >= volume->width || y >= volume->height || z >= volume->depth) {
        return NULL;
    }
    return &volume->voxels[z][y][x];
}

bool tomo_volume_set(TomoVolume *volume, size_t x, size_t y, size_t z, TomoVoxel voxel) {
    if (!volume || x >= volume->width || y >= volume->height || z >= volume->depth) {
        return false;
    }
    volume->voxels[z][y][x] = voxel;
    return true;
}

void tomo_volume_clear(TomoVolume *volume) {
    if (!volume) return;
    
    for (size_t z = 0; z < volume->depth; z++) {
        for (size_t y = 0; y < volume->height; y++) {
            for (size_t x = 0; x < volume->width; x++) {
                TomoVoxel *v = &volume->voxels[z][y][x];
                v->density = 0.0;
                v->entropy = 0.0;
                v->polarity = RIFT_POLARITY_EPSILON;
                v->occupied = false;
                v->data = NULL;
            }
        }
    }
}

size_t tomo_volume_occupied_count(const TomoVolume *volume) {
    if (!volume) return 0;
    
    size_t count = 0;
    for (size_t z = 0; z < volume->depth; z++) {
        for (size_t y = 0; y < volume->height; y++) {
            for (size_t x = 0; x < volume->width; x++) {
                if (volume->voxels[z][y][x].occupied) {
                    count++;
                }
            }
        }
    }
    return count;
}

/* ============================================================================
 * Coordinate Transformations
 * ============================================================================ */
TomoPolar tomo_cartesian_to_polar(double x, double y, double z) {
    TomoPolar polar;
    polar.r = sqrt(x*x + y*y + z*z);
    polar.theta = atan2(y, x);
    polar.phi = acos(z / polar.r);
    return polar;
}

RiftCoordinate tomo_polar_to_cartesian(TomoPolar polar) {
    RiftCoordinate coord;
    coord.x = polar.r * sin(polar.phi) * cos(polar.theta);
    coord.y = polar.r * sin(polar.phi) * sin(polar.theta);
    coord.z = polar.r * cos(polar.phi);
    coord.confidence = 1.0;
    coord.polarity = RIFT_POLARITY_POSITIVE;
    return coord;
}

double tomo_distance(const RiftCoordinate *a, const RiftCoordinate *b) {
    if (!a || !b) return INFINITY;
    
    double dx = a->x - b->x;
    double dy = a->y - b->y;
    double dz = a->z - b->z;
    
    return sqrt(dx*dx + dy*dy + dz*dz);
}

double tomo_distance_3d(double x1, double y1, double z1, double x2, double y2, double z2) {
    double dx = x2 - x1;
    double dy = y2 - y1;
    double dz = z2 - z1;
    return sqrt(dx*dx + dy*dy + dz*dz);
}

/* ============================================================================
 * Ray Casting
 * ============================================================================ */
TomoScanResult tomo_ray_cast(TomoVolume *volume, TomoRay ray) {
    TomoScanResult result = {0};
    result.hit = false;
    result.distance = INFINITY;
    result.attenuation = 1.0;
    
    if (!volume) return result;
    
    /* Simple grid traversal */
    double step = volume->resolution * 0.5;
    double t = 0.0;
    
    while (t < ray.length) {
        double px = ray.origin[0] + ray.direction[0] * t;
        double py = ray.origin[1] + ray.direction[1] * t;
        double pz = ray.origin[2] + ray.direction[2] * t;
        
        /* Check bounds */
        if (px < volume->bounds[0] || px >= volume->bounds[1] ||
            py < volume->bounds[2] || py >= volume->bounds[3] ||
            pz < volume->bounds[4] || pz >= volume->bounds[5]) {
            break;
        }
        
        /* Convert to grid coordinates */
        size_t gx = (size_t)(px / volume->resolution);
        size_t gy = (size_t)(py / volume->resolution);
        size_t gz = (size_t)(pz / volume->resolution);
        
        if (gx < volume->width && gy < volume->height && gz < volume->depth) {
            TomoVoxel *v = &volume->voxels[gz][gy][gx];
            
            if (v->occupied) {
                result.hit = true;
                result.distance = t;
                result.voxel = v;
                result.attenuation = 1.0 - v->density;
                result.reflected = v->polarity;
                return result;
            }
        }
        
        t += step;
    }
    
    return result;
}

/* ============================================================================
 * Smoothing Operations
 * ============================================================================ */
double tomo_smooth_edges(double sides, int iterations) {
    double current = sides * tan(TOMO_PI / sides);
    
    for (int i = 0; i < iterations; i++) {
        current = (current + (2 * sqrt(current * TOMO_PI))) / 2.0;
    }
    
    return current;
}

double tomo_approximate_pi(int iterations) {
    /* Polygon approximation of pi */
    double sides = 6.0;  /* Start with hexagon */
    
    for (int i = 0; i < iterations; i++) {
        sides *= 2;
    }
    
    return sides * sin(TOMO_PI / sides);
}

double tomo_approximate_e(int iterations) {
    /* Taylor series approximation */
    double e = 1.0;
    double factorial = 1.0;
    
    for (int i = 1; i <= iterations; i++) {
        factorial *= i;
        e += 1.0 / factorial;
    }
    
    return e;
}

/* ============================================================================
 * Entropy Calculations
 * ============================================================================ */
double tomo_entropy_shannon(const TomoVolume *volume) {
    if (!volume) return 0.0;
    
    /* Calculate Shannon entropy of voxel densities */
    double total_density = 0.0;
    size_t occupied = 0;
    
    for (size_t z = 0; z < volume->depth; z++) {
        for (size_t y = 0; y < volume->height; y++) {
            for (size_t x = 0; x < volume->width; x++) {
                if (volume->voxels[z][y][x].occupied) {
                    total_density += volume->voxels[z][y][x].density;
                    occupied++;
                }
            }
        }
    }
    
    if (occupied == 0 || total_density == 0.0) return 0.0;
    
    double entropy = 0.0;
    for (size_t z = 0; z < volume->depth; z++) {
        for (size_t y = 0; y < volume->height; y++) {
            for (size_t x = 0; x < volume->width; x++) {
                if (volume->voxels[z][y][x].occupied) {
                    double p = volume->voxels[z][y][x].density / total_density;
                    if (p > 0.0) {
                        entropy -= p * log2(p);
                    }
                }
            }
        }
    }
    
    return entropy;
}

/* ============================================================================
 * Polar Rotation (90-degree system)
 * ============================================================================ */
RiftCoordinate tomo_rotate_90_x(const RiftCoordinate *point) {
    RiftCoordinate result;
    result.x = point->x;
    result.y = -point->z;
    result.z = point->y;
    result.confidence = point->confidence;
    result.polarity = point->polarity;
    return result;
}

RiftCoordinate tomo_rotate_90_y(const RiftCoordinate *point) {
    RiftCoordinate result;
    result.x = point->z;
    result.y = point->y;
    result.z = -point->x;
    result.confidence = point->confidence;
    result.polarity = point->polarity;
    return result;
}

RiftCoordinate tomo_rotate_90_z(const RiftCoordinate *point) {
    RiftCoordinate result;
    result.x = -point->y;
    result.y = point->x;
    result.z = point->z;
    result.confidence = point->confidence;
    result.polarity = point->polarity;
    return result;
}

RiftCoordinate tomo_rotate_arbitrary(const RiftCoordinate *point, double angle_x, double angle_y, double angle_z) {
    RiftCoordinate result = *point;
    
    /* Rotate around X */
    if (angle_x != 0.0) {
        double cy = cos(angle_x);
        double sy = sin(angle_x);
        double y = result.y;
        double z = result.z;
        result.y = y * cy - z * sy;
        result.z = y * sy + z * cy;
    }
    
    /* Rotate around Y */
    if (angle_y != 0.0) {
        double cx = cos(angle_y);
        double sx = sin(angle_y);
        double x = result.x;
        double z = result.z;
        result.x = x * cx + z * sx;
        result.z = -x * sx + z * cx;
    }
    
    /* Rotate around Z */
    if (angle_z != 0.0) {
        double cz = cos(angle_z);
        double sz = sin(angle_z);
        double x = result.x;
        double y = result.y;
        result.x = x * cz - y * sz;
        result.y = x * sz + y * cz;
    }
    
    return result;
}

/* ============================================================================
 * Work and Force Calculations
 * ============================================================================ */
double tomo_calculate_work(double force, double distance, double angle) {
    /* Work = Force × Distance × cos(angle) */
    return force * distance * cos(angle);
}

double tomo_calculate_force(double mass, double acceleration) {
    /* F = ma */
    return mass * acceleration;
}

double tomo_calculate_energy(double space_volume, double time) {
    /* Energy density calculation */
    if (time <= 0.0) return 0.0;
    return space_volume / time;
}

double tomo_calculate_halfway_point(double start, double end) {
    return (start + end) / 2.0;
}

/* ============================================================================
 * Space-Time Calculations
 * ============================================================================ */
double tomo_space_time_volume(double space, double time) {
    return space * time;
}

double tomo_space_time_density(double mass, double volume) {
    if (volume <= 0.0) return 0.0;
    return mass / volume;
}

double tomo_resolution_time(double space_cubed, double time_seconds) {
    if (time_seconds <= 0.0) return 0.0;
    double result = space_cubed / time_seconds;
    /* Apply cube root to normalize */
    return pow(result, 1.0 / 3.0);
}

/* ============================================================================
 * Hex Grid Operations
 * ============================================================================ */
TomoHexCoord tomo_cartesian_to_hex(double x, double y) {
    TomoHexCoord hex;
    hex.q = (int)(sqrt(3.0)/3.0 * x - 1.0/3.0 * y);
    hex.r = (int)(2.0/3.0 * y);
    hex.s = -hex.q - hex.r;
    return hex;
}

RiftCoordinate tomo_hex_to_cartesian(TomoHexCoord hex) {
    RiftCoordinate coord;
    coord.x = sqrt(3.0) * hex.q + sqrt(3.0)/2.0 * hex.r;
    coord.y = 3.0/2.0 * hex.r;
    coord.z = 0.0;
    coord.confidence = 1.0;
    coord.polarity = RIFT_POLARITY_POSITIVE;
    return coord;
}

int tomo_hex_distance(TomoHexCoord a, TomoHexCoord b) {
    return (abs(a.q - b.q) + abs(a.r - b.r) + abs(a.s - b.s)) / 2;
}

/* ============================================================================
 * Utility Functions
 * ============================================================================ */
const char* tomo_unit_tostring(SpatialUnit unit) {
    switch (unit) {
        case UNIT_BYTES: return "bytes";
        case UNIT_KILOBYTES: return "KB";
        case UNIT_MEGABYTES: return "MB";
        case UNIT_SECONDS: return "s";
        case UNIT_MILLISECONDS: return "ms";
        default: return "unknown";
    }
}

double tomo_bytes_to_unit(size_t bytes, SpatialUnit unit) {
    switch (unit) {
        case UNIT_BYTES: return (double)bytes;
        case UNIT_KILOBYTES: return (double)bytes / 1024.0;
        case UNIT_MEGABYTES: return (double)bytes / (1024.0 * 1024.0);
        default: return (double)bytes;
    }
}

void tomo_log_volume_stats(const TomoVolume *volume) {
    if (!volume) return;
    
    printf("[TOMO] Volume: %zux%zux%zu (resolution: %.4f)\n",
           volume->width, volume->height, volume->depth, volume->resolution);
    printf("[TOMO] Bounds: [%.2f, %.2f] x [%.2f, %.2f] x [%.2f, %.2f]\n",
           volume->bounds[0], volume->bounds[1],
           volume->bounds[2], volume->bounds[3],
           volume->bounds[4], volume->bounds[5]);
    printf("[TOMO] Occupied voxels: %zu / %zu\n",
           tomo_volume_occupied_count(volume),
           volume->width * volume->height * volume->depth);
}

void tomo_log_scan_result(const TomoScanResult *result) {
    if (!result) return;
    
    if (result->hit) {
        printf("[TOMO] Hit at distance %.4f, attenuation: %.4f\n",
               result->distance, result->attenuation);
    } else {
        printf("[TOMO] No hit\n");
    }
}
