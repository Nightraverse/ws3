/*
 * trimesh.h
 *
 * Computer Graphics course
 * Dept of Computing Science, Umea University
 * Niclas Borlin, niclas.borlin@cs.umu.se
 */

#pragma once

#include <cstddef>
#include <stdexcept>
#include <vector>
#include <glm/glm.hpp>

// A triangle mesh stored as CPU-side data only (no OpenGL objects).
//
// Vertex positions are mandatory. Normals and texture coordinates are
// optional: if present, there is exactly one per vertex, in the same
// order as the positions (parallel arrays). Triangles are given as
// indices into these arrays, three per triangle.
class TriMesh {
public:
    TriMesh() = default;

    // ---- Sizes and presence ----
    std::size_t numVertices() const   { return m_positions.size(); }
    std::size_t numIndices() const    { return m_indices.size(); }
    std::size_t numTriangles() const  { return m_indices.size() / 3; }

    bool hasNormals() const {
        return !m_normals.empty() && m_normals.size() == m_positions.size();
    }
    bool hasTexCoords() const {
        return !m_texCoords.empty() && m_texCoords.size() == m_positions.size();
    }

    // ---- Building the mesh ----
    // Call addPosition() for every vertex, and addNormal()/addTexCoord()
    // for every vertex or for none.
    void addPosition(const glm::vec3& p) { m_positions.push_back(p); }
    void addNormal(const glm::vec3& n)   { m_normals.push_back(n); }
    void addTexCoord(const glm::vec2& t) { m_texCoords.push_back(t); }

    // Add one triangle by vertex numbers. Throws std::out_of_range if
    // an index refers to a vertex that has not been added yet.
    void addTriangle(unsigned int a, unsigned int b, unsigned int c) {
        const std::size_t n = m_positions.size();
        if (a >= n || b >= n || c >= n)
            throw std::out_of_range("TriMesh::addTriangle: index out of range");
        m_indices.push_back(a);
        m_indices.push_back(b);
        m_indices.push_back(c);
    }

    // ---- Whole-array access (e.g., for uploading to buffers) ----
    // The arrays are empty if the attribute is absent.
    const std::vector<glm::vec3>& getPositions() const { return m_positions; }
    const std::vector<glm::vec3>& getNormals() const   { return m_normals; }
    const std::vector<glm::vec2>& getTexCoords() const { return m_texCoords; }
    const std::vector<unsigned int>& getIndices() const { return m_indices; }

    // ---- Single-element access (throws std::out_of_range) ----
    // For normals and texture coordinates, check hasNormals() or
    // hasTexCoords() first.
    const glm::vec3& position(std::size_t i) const { return m_positions.at(i); }
    const glm::vec3& normal(std::size_t i) const   { return m_normals.at(i); }
    const glm::vec2& texCoord(std::size_t i) const { return m_texCoords.at(i); }

    // Vertex numbers of triangle t (0 <= t < numTriangles())
    glm::uvec3 triangle(std::size_t t) const {
        if (t >= numTriangles())
            throw std::out_of_range("TriMesh::triangle: index out of range");
        return glm::uvec3(m_indices[3*t], m_indices[3*t + 1], m_indices[3*t + 2]);
    }

    // ---- Housekeeping ----
    void clear() {
        m_positions.clear();
        m_normals.clear();
        m_texCoords.clear();
        m_indices.clear();
    }

    // True if the optional arrays are either empty or have one entry
    // per vertex, the index count is a multiple of 3, and all indices
    // refer to existing vertices.
    bool isConsistent() const {
        if ((!m_normals.empty() && m_normals.size() != m_positions.size()) ||
            (!m_texCoords.empty() && m_texCoords.size() != m_positions.size()) ||
            m_indices.size() % 3 != 0)
            return false;
        for (unsigned int i : m_indices)
            if (i >= m_positions.size())
                return false;
        return true;
    }

    // Print a human-readable description. At most maxRows vertices and
    // triangles are listed (use TriMesh::all for everything).
    static const std::size_t all = std::numeric_limits<std::size_t>::max();

    void print(std::ostream& os, std::size_t maxRows = 10) const;

    // Load a tinyobj file and convert to a TriMesh. If triangulate is
    // true, uses tinyobjload's algorithm, otherwise a simpler one.
    void load(std::filesystem::path file, std::filesystem::path mtrlDir,
	bool triangulate, bool verbose);

    // Return the corners of the bounding box of the used positions
    glm::vec3 minPt(void) const;
    glm::vec3 maxPt(void) const;
    
private:
    std::vector<glm::vec3> m_positions;
    std::vector<glm::vec3> m_normals;       // empty if absent
    std::vector<glm::vec2> m_texCoords;     // empty if absent
    std::vector<unsigned int> m_indices;    // 3 per triangle
};

inline std::ostream& operator<<(std::ostream& os, const TriMesh& mesh)
{
    mesh.print(os);
    return os;
}
