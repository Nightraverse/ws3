/*
 * trimesh.cpp
 *
 * Computer Graphics course
 * Dept of Computing Science, Umea University
 * Niclas Borlin, niclas.borlin@cs.umu.se
 */

#include <iomanip>
#include <limits>
#include <ostream>
#include <filesystem>
#include <iostream>
#include "trimesh.h"

#define TINYOBJLOADER_IMPLEMENTATION
#include "tiny_obj_loader.h"

// To get rid of unused functions warnings
void dummy(void)
{
    const char **s = NULL;
    tinyobj::vertex_index_t *t=NULL;
    tinyobj::warning_context w;
    tinyobj::parseRawTriple(s);
    tinyobj::parseTagTriple(s);
    tinyobj::parseTriple(s, 0, 0, 0, t, w);
}

// Print a tinyobj object
static void PrintInfo(const tinyobj::attrib_t& attrib,
                      const std::vector<tinyobj::shape_t>& shapes,
                      const std::vector<tinyobj::material_t>& materials) {
    std::cout << "# of vertices  : " << (attrib.vertices.size() / 3) << std::endl;
    std::cout << "# of normals   : " << (attrib.normals.size() / 3) << std::endl;
    std::cout << "# of texcoords : " << (attrib.texcoords.size() / 2)
	      << std::endl;

    std::cout << "# of shapes    : " << shapes.size() << std::endl;
    std::cout << "# of materials : " << materials.size() << std::endl;

    for (size_t v = 0; v < attrib.vertices.size() / 3; v++) {
	printf("  v[%ld] = (%f, %f, %f)\n", static_cast<long>(v),
		static_cast<const double>(attrib.vertices[3 * v + 0]),
		static_cast<const double>(attrib.vertices[3 * v + 1]),
		static_cast<const double>(attrib.vertices[3 * v + 2]));
    }
    
    for (size_t v = 0; v < attrib.normals.size() / 3; v++) {
	printf("  n[%ld] = (%f, %f, %f)\n", static_cast<long>(v),
		static_cast<const double>(attrib.normals[3 * v + 0]),
		static_cast<const double>(attrib.normals[3 * v + 1]),
		static_cast<const double>(attrib.normals[3 * v + 2]));
    }
    
    for (size_t v = 0; v < attrib.texcoords.size() / 2; v++) {
	printf("  uv[%ld] = (%f, %f)\n", static_cast<long>(v),
		static_cast<const double>(attrib.texcoords[2 * v + 0]),
		static_cast<const double>(attrib.texcoords[2 * v + 1]));
    }

    // For each shape
    for (size_t i = 0; i < shapes.size(); i++) {
	printf("shape[%ld].name = %s\n", static_cast<long>(i),
		shapes[i].name.c_str());
	printf("Size of shape[%ld].mesh.indices: %lu\n", static_cast<long>(i),
		static_cast<unsigned long>(shapes[i].mesh.indices.size()));
	printf("Size of shape[%ld].lines.indices: %lu\n", static_cast<long>(i),
		static_cast<unsigned long>(shapes[i].lines.indices.size()));
	printf("Size of shape[%ld].points.indices: %lu\n", static_cast<long>(i),
		static_cast<unsigned long>(shapes[i].points.indices.size()));
	
	size_t index_offset = 0;
	
	assert(shapes[i].mesh.num_face_vertices.size() ==
		shapes[i].mesh.material_ids.size());
	
	assert(shapes[i].mesh.num_face_vertices.size() ==
		shapes[i].mesh.smoothing_group_ids.size());

	printf("shape[%ld].num_faces: %lu\n", static_cast<long>(i),
		static_cast<unsigned long>(shapes[i].mesh.num_face_vertices.size()));
	
	// For each face
	for (size_t f = 0; f < shapes[i].mesh.num_face_vertices.size(); f++) {
	    size_t fnum = shapes[i].mesh.num_face_vertices[f];

	    printf("  face[%ld].fnum = %ld\n", static_cast<long>(f),
			static_cast<unsigned long>(fnum));

	    // For each vertex in the face
	    for (size_t v = 0; v < fnum; v++) {
		tinyobj::index_t idx = shapes[i].mesh.indices[index_offset + v];
		printf("    face[%ld].v[%ld].idx = %d/%d/%d\n", static_cast<long>(f),
				static_cast<long>(v), idx.vertex_index, idx.normal_index,
				idx.texcoord_index);
	    }

	    printf("  face[%ld].material_id = %d\n", static_cast<long>(f),
			shapes[i].mesh.material_ids[f]);
	    printf("  face[%ld].smoothing_group_id = %d\n", static_cast<long>(f),
			shapes[i].mesh.smoothing_group_ids[f]);
	    
	    index_offset += fnum;
	}

	printf("shape[%ld].num_tags: %lu\n", static_cast<long>(i),
		static_cast<unsigned long>(shapes[i].mesh.tags.size()));
	for (size_t t = 0; t < shapes[i].mesh.tags.size(); t++) {
	    printf("  tag[%ld] = %s ", static_cast<long>(t),
			shapes[i].mesh.tags[t].name.c_str());
	    printf(" ints: [");
	    for (size_t j = 0; j < shapes[i].mesh.tags[t].intValues.size(); ++j) {
		printf("%ld", static_cast<long>(shapes[i].mesh.tags[t].intValues[j]));
		if (j < (shapes[i].mesh.tags[t].intValues.size() - 1)) {
		    printf(", ");
		}
	    }
	    printf("]");

	    printf(" floats: [");
	    for (size_t j = 0; j < shapes[i].mesh.tags[t].floatValues.size(); ++j) {
		printf("%f", static_cast<const double>(
				    shapes[i].mesh.tags[t].floatValues[j]));
		if (j < (shapes[i].mesh.tags[t].floatValues.size() - 1)) {
		    printf(", ");
		}
	    }
	    printf("]");

	    printf(" strings: [");
	    for (size_t j = 0; j < shapes[i].mesh.tags[t].stringValues.size(); ++j) {
		printf("%s", shapes[i].mesh.tags[t].stringValues[j].c_str());
		if (j < (shapes[i].mesh.tags[t].stringValues.size() - 1)) {
		    printf(", ");
		}
	    }
	    printf("]");
	    printf("\n");
	}
    }

    for (size_t i = 0; i < materials.size(); i++) {
	continue;
	printf("material[%ld].name = %s\n", static_cast<long>(i),
		materials[i].name.c_str());
	printf("  material.Ka = (%f, %f ,%f)\n",
		static_cast<const double>(materials[i].ambient[0]),
		static_cast<const double>(materials[i].ambient[1]),
		static_cast<const double>(materials[i].ambient[2]));
	printf("  material.Kd = (%f, %f ,%f)\n",
		static_cast<const double>(materials[i].diffuse[0]),
		static_cast<const double>(materials[i].diffuse[1]),
		static_cast<const double>(materials[i].diffuse[2]));
	printf("  material.Ks = (%f, %f ,%f)\n",
		static_cast<const double>(materials[i].specular[0]),
		static_cast<const double>(materials[i].specular[1]),
		static_cast<const double>(materials[i].specular[2]));
	printf("  material.Tr = (%f, %f ,%f)\n",
		static_cast<const double>(materials[i].transmittance[0]),
		static_cast<const double>(materials[i].transmittance[1]),
		static_cast<const double>(materials[i].transmittance[2]));
	printf("  material.Ke = (%f, %f ,%f)\n",
		static_cast<const double>(materials[i].emission[0]),
		static_cast<const double>(materials[i].emission[1]),
		static_cast<const double>(materials[i].emission[2]));
	printf("  material.Ns = %f\n",
		static_cast<const double>(materials[i].shininess));
	printf("  material.Ni = %f\n", static_cast<const double>(materials[i].ior));
	printf("  material.dissolve = %f\n",
		static_cast<const double>(materials[i].dissolve));
	printf("  material.illum = %d\n", materials[i].illum);
	printf("  material.map_Ka = %s\n", materials[i].ambient_texname.c_str());
	printf("  material.map_Kd = %s\n", materials[i].diffuse_texname.c_str());
	printf("  material.map_Ks = %s\n", materials[i].specular_texname.c_str());
	printf("  material.map_Ns = %s\n",
		materials[i].specular_highlight_texname.c_str());
	printf("  material.map_bump = %s\n", materials[i].bump_texname.c_str());
	printf("    bump_multiplier = %f\n",
		static_cast<const double>(materials[i].bump_texopt.bump_multiplier));
	printf("  material.map_d = %s\n", materials[i].alpha_texname.c_str());
	printf("  material.disp = %s\n", materials[i].displacement_texname.c_str());
	printf("  <<PBR>>\n");
	printf("  material.Pr     = %f\n", static_cast<const double>(materials[i].roughness));
	printf("  material.Pm     = %f\n", static_cast<const double>(materials[i].metallic));
	printf("  material.Ps     = %f\n", static_cast<const double>(materials[i].sheen));
	printf("  material.Pc     = %f\n", static_cast<const double>(materials[i].clearcoat_thickness));
	printf("  material.Pcr    = %f\n", static_cast<const double>(materials[i].clearcoat_roughness));
	printf("  material.aniso  = %f\n", static_cast<const double>(materials[i].anisotropy));
	printf("  material.anisor = %f\n", static_cast<const double>(materials[i].anisotropy_rotation));
	printf("  material.map_Ke = %s\n", materials[i].emissive_texname.c_str());
	printf("  material.map_Pr = %s\n", materials[i].roughness_texname.c_str());
	printf("  material.map_Pm = %s\n", materials[i].metallic_texname.c_str());
	printf("  material.map_Ps = %s\n", materials[i].sheen_texname.c_str());
	printf("  material.norm   = %s\n", materials[i].normal_texname.c_str());
	std::map<std::string, std::string>::const_iterator it(
	    materials[i].unknown_parameter.begin());
	std::map<std::string, std::string>::const_iterator itEnd(
	    materials[i].unknown_parameter.end());

	for (; it != itEnd; it++) {
	    printf("  material.%s = %s\n", it->first.c_str(), it->second.c_str());
	}
	printf("\n");
    }
}

void TriMesh::print(std::ostream& os, std::size_t maxRows) const
{
    // Save and restore the caller's formatting
    const std::ios_base::fmtflags flags = os.flags();
    const std::streamsize prec = os.precision();
    os << std::fixed << std::setprecision(3);

    os << "TriMesh: " << numVertices() << " vertices, "
       << numTriangles() << " triangles, normals: "
       << (hasNormals() ? "yes" : "no") << ", texcoords: "
       << (hasTexCoords() ? "yes" : "no")
       << (isConsistent() ? "" : "  [INCONSISTENT]") << '\n';

    const std::size_t nv = std::min(numVertices(), maxRows);
    for (std::size_t i = 0; i < nv; ++i) {
	os << "  v " << i << ": " << m_positions[i].x << ' '
	   << m_positions[i].y << ' ' << m_positions[i].z;
	if (hasNormals())
	    os << "  n: " << m_normals[i].x << ' ' << m_normals[i].y
	       << ' ' << m_normals[i].z;
	if (hasTexCoords())
	    os << "  t: " << m_texCoords[i].x << ' ' << m_texCoords[i].y;
	os << '\n';
    }
    if (nv < numVertices())
	os << "  ... " << numVertices() - nv << " more vertices\n";

    const std::size_t nt = std::min(numTriangles(), maxRows);
    for (std::size_t t = 0; t < nt; ++t)
	os << "  f " << t << ": " << m_indices[3*t] << ' '
	   << m_indices[3*t + 1] << ' ' << m_indices[3*t + 2] << '\n';
    if (nt < numTriangles())
	os << "  ... " << numTriangles() - nt << " more triangles\n";

    os.flags(flags);
    os.precision(prec);
}

// Load a tinyobj file and convert to a TriMesh. If triangulate is
// true, uses tinyobjload's algorithm, otherwise a simpler one.
void TriMesh::load(std::filesystem::path file, std::filesystem::path mtrlDir,
	           bool triangulate, bool verbose)
{
    tinyobj::ObjReaderConfig reader_config;
    reader_config.mtl_search_path = mtrlDir;
    reader_config.triangulate = triangulate;

    std::error_code ec;   // the ec overloads return false instead of throwing
    
    if (!std::filesystem::is_directory(mtrlDir, ec)) {
        std::cerr << "Error: '" << mtrlDir.string()
                  << "' does not exist or is not a directory.\n";
        throw std::runtime_error("Error: '" + mtrlDir.string() + "' does not exist or is not a directory.");
    }
    
    if (!std::filesystem::is_regular_file(file, ec)) {
        std::cerr << "Error: '" << file.string()
                  << "' does not exist or is not a regular file.\n";
        throw std::runtime_error("Error: '" + file.string() + "' does not exist or is not a regular file.");
    }
    
    tinyobj::ObjReader reader;

    if (!reader.ParseFromFile(file, reader_config)) {
	if (!reader.Error().empty()) {
	    std::cerr << "TinyObjReader: " << reader.Error();
	    throw std::runtime_error("TinyObjReader: " + reader.Error());
	}
	throw std::runtime_error("TinyObjReader: Unknown error parsing" + file.string());
    }

    if (!reader.Warning().empty()) {
	std::cout << "TinyObjReader: " << reader.Warning();
    }

    auto& attrib = reader.GetAttrib();
    auto& shapes = reader.GetShapes();
    auto& materials = reader.GetMaterials();

    if (verbose) {
	PrintInfo(attrib, shapes, materials);
    }

    // First, transfer the vertex positions
    
    // Pre-allocate the vertex array
    std::vector<glm::vec3> pos(attrib.vertices.size() / 3);

    for (size_t v = 0; v < attrib.vertices.size() / 3; v++) {
	if (verbose) {
	    printf("Transferring v[%ld] = (%f, %f, %f)\n", static_cast<long>(v),
			static_cast<const double>(attrib.vertices[3 * v + 0]),
			static_cast<const double>(attrib.vertices[3 * v + 1]),
			static_cast<const double>(attrib.vertices[3 * v + 2]));
	}
	float vx = attrib.vertices[3 * v + 0];
	float vy = attrib.vertices[3 * v + 1];
	float vz = attrib.vertices[3 * v + 2];
	pos.at(v) = glm::vec3(vx, vy, vz);
    }

    // Vertex indices; will be used in groups of 3
    std::vector<unsigned int> ix;
    
    // Now, transfer shapes
    for (size_t s = 0; s < shapes.size(); s++) {
	if (verbose) {
	    printf("Transferring shape %ld (%ld faces):\n", s,
			shapes[s].mesh.num_face_vertices.size());
	}
	// Next un-referred to vertex
	size_t index_offset = 0;
	// Loop over faces(polygon)
	for (size_t f = 0; f < shapes[s].mesh.num_face_vertices.size(); f++) {
	    size_t fv = size_t(shapes[s].mesh.num_face_vertices[f]);
	    if (verbose) {
		printf("\tTransferring face %ld (%ld vertices):\n", f, fv);
	    }
	    for (size_t t = 2; t < fv; t++) {
		size_t a = shapes[s].mesh.indices[index_offset + 0].vertex_index;
		size_t b = shapes[s].mesh.indices[index_offset + t - 1].vertex_index;
		size_t c = shapes[s].mesh.indices[index_offset + t].vertex_index;
		if (verbose) {
		    printf("\t\tAdding triangle (%ld, %ld, %ld)\n", a, b, c);
		}
		const std::size_t n = pos.size();
		if (a >= n || b >= n || c >= n)
		    throw std::out_of_range("TriMesh::addTriangle: index out of range");
		
		ix.push_back(a);
		ix.push_back(b);
		ix.push_back(c);
	    }
	    index_offset += fv;
	}
    }
    clear();
    m_positions = std::move(pos);
    m_indices = std::move(ix);
}

glm::vec3 TriMesh::minPt(void) const
{
    glm::vec3 min{ std::numeric_limits<float>::max()};

    // Iterate through each index to only work on used vertices
    for (size_t i = 0; i < m_indices.size(); i++) {
	unsigned int ix = m_indices[i];
	if (m_positions[ix].x < min.x) {
	    min.x = m_positions[ix].x;
	}
	if (m_positions[ix].y < min.y) {
	    min.y = m_positions[ix].y;
	}
	if (m_positions[ix].z < min.z) {
	    min.z = m_positions[ix].z;
	}
    }
    return min;
}

glm::vec3 TriMesh::maxPt(void) const
{
    glm::vec3 max{-std::numeric_limits<float>::max()};

    // Iterate through each index to only work on used vertices
    for (size_t i = 0; i < m_indices.size(); i++) {
	unsigned int ix = m_indices[i];
	if (m_positions[ix].x > max.x) {
	    max.x = m_positions[ix].x;
	}
	if (m_positions[ix].y > max.y) {
	    max.y = m_positions[ix].y;
	}
	if (m_positions[ix].z > max.z) {
	    max.z = m_positions[ix].z;
	}
    }
    return max;
}
