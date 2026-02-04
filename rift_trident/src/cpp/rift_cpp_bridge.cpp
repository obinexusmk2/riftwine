/**
 * @file rift_cpp_bridge.cpp
 * @brief RIFT C++ Bridge - Modern C++ wrapper for Trident Consensus
 */

#include <rift/rift.h>
#include <rift/trident.h>
#include <rift/tomography.h>

#include <memory>
#include <string>
#include <vector>
#include <map>
#include <functional>
#include <stdexcept>
#include <iostream>

namespace rift {

/* ============================================================================
 * Forward Declarations
 * ============================================================================ */
class Node;
class Graph;
class Module;

/* ============================================================================
 * Version Class (SemVerX)
 * ============================================================================ */
class Version {
public:
    uint32_t major;
    SemVerState major_state;
    uint32_t minor;
    SemVerState minor_state;
    uint32_t patch;
    SemVerState patch_state;
    RiftPolarity polarity;
    uint32_t build;

    Version(uint32_t maj = 0, uint32_t min = 0, uint32_t pat = 0)
        : major(maj), major_state(SEMVER_STABLE),
          minor(min), minor_state(SEMVER_STABLE),
          patch(pat), patch_state(SEMVER_STABLE),
          polarity(RIFT_POLARITY_POSITIVE), build(0) {}

    static Version parse(const std::string& str) {
        Version v;
        RiftVersion rv = rift_semver_parse(str.c_str());
        v.major = rv.major;
        v.major_state = rv.major_state;
        v.minor = rv.minor;
        v.minor_state = rv.minor_state;
        v.patch = rv.patch;
        v.patch_state = rv.patch_state;
        v.polarity = rv.polarity;
        v.build = rv.build;
        return v;
    }

    std::string toString() const {
        char buffer[256];
        RiftVersion rv = toCVersion();
        rift_semver_tostring(rv, buffer, sizeof(buffer));
        return std::string(buffer);
    }

    bool compatibleWith(const Version& other) const {
        RiftVersion a = toCVersion();
        RiftVersion b = other.toCVersion();
        return rift_semver_compatible(a, b);
    }

    int compare(const Version& other) const {
        RiftVersion a = toCVersion();
        RiftVersion b = other.toCVersion();
        return rift_semver_compare(a, b);
    }

    bool operator==(const Version& other) const { return compare(other) == 0; }
    bool operator!=(const Version& other) const { return compare(other) != 0; }
    bool operator<(const Version& other) const { return compare(other) < 0; }
    bool operator>(const Version& other) const { return compare(other) > 0; }

private:
    RiftVersion toCVersion() const {
        RiftVersion rv;
        rv.major = major;
        rv.major_state = major_state;
        rv.minor = minor;
        rv.minor_state = minor_state;
        rv.patch = patch;
        rv.patch_state = patch_state;
        rv.polarity = polarity;
        rv.build = build;
        return rv;
    }
};

/* ============================================================================
 * Coordinate Class (Tomography)
 * ============================================================================ */
class Coordinate {
public:
    double x, y, z;
    double confidence;
    RiftPolarity polarity;

    Coordinate(double x_ = 0.0, double y_ = 0.0, double z_ = 0.0)
        : x(x_), y(y_), z(z_), confidence(1.0), polarity(RIFT_POLARITY_POSITIVE) {}

    double distanceTo(const Coordinate& other) const {
        return tomo_distance_3d(x, y, z, other.x, other.y, other.z);
    }

    Coordinate rotate90X() const {
        RiftCoordinate rc = {x, y, z, confidence, polarity};
        RiftCoordinate result = tomo_rotate_90_x(&rc);
        return Coordinate(result.x, result.y, result.z);
    }

    Coordinate rotate90Y() const {
        RiftCoordinate rc = {x, y, z, confidence, polarity};
        RiftCoordinate result = tomo_rotate_90_y(&rc);
        return Coordinate(result.x, result.y, result.z);
    }

    Coordinate rotate90Z() const {
        RiftCoordinate rc = {x, y, z, confidence, polarity};
        RiftCoordinate result = tomo_rotate_90_z(&rc);
        return Coordinate(result.x, result.y, result.z);
    }
};

/* ============================================================================
 * Node Class (Trident)
 * ============================================================================ */
class Node {
public:
    using Ptr = std::shared_ptr<Node>;

    Node(TridentNode* node) : c_node_(node) {}
    ~Node() = default;

    std::string getName() const { return c_node_->name; }
    std::string getId() const { return c_node_->id; }
    
    bool isBound() const { return c_node_->is_bound; }
    RiftPolarity getPolarity() const { return c_node_->polarity; }
    double getConfidence() const { return c_node_->confidence; }
    
    void setVersion(const Version& v) {
        c_node_->version = v.toCVersion();
    }
    
    Version getVersion() const {
        Version v;
        v.major = c_node_->version.major;
        v.major_state = c_node_->version.major_state;
        v.minor = c_node_->version.minor;
        v.minor_state = c_node_->version.minor_state;
        v.patch = c_node_->version.patch;
        v.patch_state = c_node_->version.patch_state;
        v.polarity = c_node_->version.polarity;
        v.build = c_node_->version.build;
        return v;
    }

    void setCoordinate(const Coordinate& coord) {
        c_node_->coordinate.x = coord.x;
        c_node_->coordinate.y = coord.y;
        c_node_->coordinate.z = coord.z;
        c_node_->coordinate.confidence = coord.confidence;
        c_node_->coordinate.polarity = coord.polarity;
    }

    Coordinate getCoordinate() const {
        Coordinate c;
        c.x = c_node_->coordinate.x;
        c.y = c_node_->coordinate.y;
        c.z = c_node_->coordinate.z;
        c.confidence = c_node_->coordinate.confidence;
        c.polarity = c_node_->coordinate.polarity;
        return c;
    }

    bool connectTo(Node::Ptr target, int incomingSlot) {
        if (!target) return false;
        return trident_node_connect(c_node_, target->c_node_, incomingSlot);
    }

    bool isConsensusReady() const {
        return trident_node_is_consensus_ready(c_node_);
    }

    bool bind() {
        return trident_node_is_consensus_ready(c_node_);
    }

    TridentNode* getCNode() const { return c_node_; }

private:
    TridentNode* c_node_;
};

/* ============================================================================
 * Graph Class (Trident)
 * ============================================================================ */
class Graph {
public:
    using Ptr = std::shared_ptr<Graph>;

    Graph(ResolutionStrategy strategy = STRATEGY_HYBRID)
        : c_graph_(trident_graph_create(strategy)) {}

    ~Graph() {
        if (c_graph_) {
            trident_graph_destroy(c_graph_);
        }
    }

    Node::Ptr addNode(const std::string& name, TridentNodeRole role, TridentPole pole) {
        TridentNode* node = trident_graph_add(c_graph_, name.c_str(), role, pole);
        if (!node) return nullptr;
        
        auto wrapper = std::make_shared<Node>(node);
        nodes_[node->id] = wrapper;
        return wrapper;
    }

    Node::Ptr findNode(const std::string& id) {
        auto it = nodes_.find(id);
        if (it != nodes_.end()) {
            return it->second;
        }
        
        TridentNode* node = trident_graph_find(c_graph_, id.c_str());
        if (!node) return nullptr;
        
        auto wrapper = std::make_shared<Node>(node);
        nodes_[id] = wrapper;
        return wrapper;
    }

    size_t size() const {
        return trident_graph_size(c_graph_);
    }

    bool checkThreePoleConsensus() {
        ThreePoleConsensus consensus = trident_three_pole_check(c_graph_);
        return consensus.x_valid && consensus.y_valid && consensus.z_valid;
    }

    double getOverallConfidence() {
        ThreePoleConsensus consensus = trident_three_pole_check(c_graph_);
        return consensus.overall_confidence;
    }

    void log() const {
        trident_log_graph(c_graph_);
    }

    TridentGraph* getCGraph() const { return c_graph_; }

private:
    TridentGraph* c_graph_;
    std::map<std::string, Node::Ptr> nodes_;
};

/* ============================================================================
 * Module Class (Dynamic Loading)
 * ============================================================================ */
class Module {
public:
    using Ptr = std::shared_ptr<Module>;
    using Symbol = void*;

    static Ptr load(const std::string& path) {
        RiftModule* mod = rift_module_load(path.c_str());
        if (!mod) {
            throw std::runtime_error(rift_module_error());
        }
        return Ptr(new Module(mod), &Module::deleter);
    }

    ~Module() {
        if (module_) {
            rift_module_unload(module_);
        }
    }

    Symbol getSymbol(const std::string& name) {
        void* sym = rift_module_symbol(module_, name.c_str());
        if (!sym) {
            throw std::runtime_error(rift_module_error());
        }
        return sym;
    }

    template<typename T>
    T* getFunction(const std::string& name) {
        return reinterpret_cast<T*>(getSymbol(name));
    }

    bool isLoaded() const { return module_ && module_->is_loaded; }
    std::string getPath() const { return module_ ? module_->path : ""; }

    static std::string getExtension() {
        return rift_module_extension();
    }

    static std::string buildPath(const std::string& name) {
        char buffer[512];
        rift_module_build_path(name.c_str(), buffer, sizeof(buffer));
        return std::string(buffer);
    }

private:
    Module(RiftModule* mod) : module_(mod) {}

    static void deleter(Module* m) {
        delete m;
    }

    RiftModule* module_;
};

/* ============================================================================
 * Tomography Volume Class
 * ============================================================================ */
class Volume {
public:
    using Ptr = std::shared_ptr<Volume>;

    Volume(size_t width, size_t height, size_t depth, double resolution)
        : c_volume_(tomo_volume_create(width, height, depth, resolution)) {
        if (!c_volume_) {
            throw std::runtime_error("Failed to create tomography volume");
        }
    }

    ~Volume() {
        if (c_volume_) {
            tomo_volume_destroy(c_volume_);
        }
    }

    size_t getWidth() const { return c_volume_->width; }
    size_t getHeight() const { return c_volume_->height; }
    size_t getDepth() const { return c_volume_->depth; }
    double getResolution() const { return c_volume_->resolution; }

    size_t getOccupiedCount() const {
        return tomo_volume_occupied_count(c_volume_);
    }

    double calculateEntropy() const {
        return tomo_entropy_shannon(c_volume_);
    }

    void clear() {
        tomo_volume_clear(c_volume_);
    }

    void logStats() const {
        tomo_log_volume_stats(c_volume_);
    }

private:
    TomoVolume* c_volume_;
};

/* ============================================================================
 * Trident Resolver Class
 * ============================================================================ */
class Resolver {
public:
    using Ptr = std::shared_ptr<Resolver>;

    Resolver(Graph::Ptr graph) : graph_(graph) {}

    bool resolveThreePole() {
        if (!graph_) return false;
        
        ThreePoleConsensus consensus = trident_three_pole_check(graph_->getCGraph());
        
        if (consensus.x_valid && consensus.y_valid && consensus.z_valid) {
            return trident_three_pole_bind(&consensus);
        }
        
        return false;
    }

    double getConfidence() {
        if (!graph_) return 0.0;
        
        ThreePoleConsensus consensus = trident_three_pole_check(graph_->getCGraph());
        return consensus.overall_confidence;
    }

private:
    Graph::Ptr graph_;
};

/* ============================================================================
 * Utility Functions
 * ============================================================================ */
namespace util {

    inline std::string polarityToString(RiftPolarity p) {
        return rift_polarity_tostring(p);
    }

    inline std::string poleToString(TridentPole pole) {
        return rift_pole_tostring(pole);
    }

    inline std::string statusToString(ConsensusStatus status) {
        return rift_consensus_tostring(status);
    }

    inline double calculateWork(double force, double distance, double angle) {
        return tomo_calculate_work(force, distance, angle);
    }

    inline Coordinate rotate90X(const Coordinate& c) {
        return c.rotate90X();
    }

    inline Coordinate rotate90Y(const Coordinate& c) {
        return c.rotate90Y();
    }

    inline Coordinate rotate90Z(const Coordinate& c) {
        return c.rotate90Z();
    }

} // namespace util

} // namespace rift

/* ============================================================================
 * Example Usage (commented out)
 * ============================================================================
 * 
 * int main() {
 *     using namespace rift;
 *     
 *     // Create graph
 *     auto graph = std::make_shared<Graph>(STRATEGY_HYBRID);
 *     
 *     // Add nodes for each pole
 *     auto x_node = graph->addNode("local_repo", NODE_ROLE_LOCAL, TRIDENT_POLE_X);
 *     auto y_node = graph->addNode("runtime", NODE_ROLE_RUNTIME, TRIDENT_POLE_Y);
 *     auto z_node = graph->addNode("remote_backup", NODE_ROLE_REMOTE, TRIDENT_POLE_Z);
 *     
 *     // Set versions
 *     x_node->setVersion(Version::parse("1.stable.0.stable.0.stable"));
 *     y_node->setVersion(Version::parse("1.stable.0.stable.0.stable"));
 *     z_node->setVersion(Version::parse("1.stable.0.stable.0.stable"));
 *     
 *     // Connect nodes
 *     x_node->connectTo(y_node, 0);
 *     z_node->connectTo(y_node, 1);
 *     
 *     // Check consensus
 *     Resolver resolver(graph);
 *     if (resolver.resolveThreePole()) {
 *         std::cout << "Three-pole consensus achieved!" << std::endl;
 *     }
 *     
 *     return 0;
 * }
 */
