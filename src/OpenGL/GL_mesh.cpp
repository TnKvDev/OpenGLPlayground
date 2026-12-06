#define TINYOBJLOADER_IMPLEMENTATION
#include "GL_mesh.h"

Mesh::Mesh(const std::string &objPath, tinyobj::ObjReaderConfig conf = {},
           Shader *shader = nullptr,
           const glm::vec3 &color = glm::vec3(1.f, 1.f, 1.f),
           const std::string &texPath = {}) {
    if (!texPath.empty()) {
        const char *texPathC = texPath.c_str();
        Texture tex(texPathC);
    }

    this->shader = shader;
    this->objectColor = color;

    tinyobj::ObjReader reader;
    if (objPath.find(".obj") != std::string::npos) {
        if (!reader.ParseFromFile(objPath, conf)) {
            std::cerr << "Failed to read " << objPath << "\n";
            return;
        }
        GetObjFileInformation(reader);
        InitReadObj();
    } else if (objPath.find(".fbx") != std::string::npos) {
        // GetFbxFileInformation(objPath);
        return;
    }

    BindBuffers();
    if (!texPath.empty()) {
        CreateTexture(texPath);
    }
}

Mesh::Mesh(const std::vector<GLfloat> vertices,
           const std::vector<GLuint> indices = {}, Shader *shader = nullptr,
           const std::string &texPath = {}) {
    if (!shader) {
        std::cerr << "ERROR::MESH::INIT << Need shader\n";
        return;
    }

    this->indices = indices;
    this->shader = shader;

    ConstructVertexVector(vertices);
    BindBuffers();

    if (!texPath.empty())
        CreateTexture(texPath);

    return;
}

// Maybe it will be needed for drawing the crosshair, but for now
// it's useless.
void Mesh::ConstructVertexVector(const std::vector<GLfloat> &vert) {
    Vertex v = {};
    std::vector<Vertex> constructed_vector = {};

    size_t size = vert.size();

    const int STRIDE = 8; // jmp 8 values to the next vertex
    for (size_t i = 0; i < size; i += STRIDE) {
        v.pos = {
            vert[i + 0],
            vert[i + 1],
            vert[i + 2],
        };

        v.color = {
            vert[i + 3],
            vert[i + 4],
            vert[i + 5],
        };

        v.normal = {vert[i + 6], vert[i + 7], vert[i + 8]};

        v.texCoords = {vert[i + 6], vert[i + 7]};

        constructed_vector.push_back(v);
        countOfVertices += 1;
    }
    this->vertices = constructed_vector;
}

// void Mesh::GetFbxFileInformation(const std::string& path) {
//	ufbx_error error;
//	const char* filename = path.c_str();
//	ufbx_load_opts opts = { };
//	opts.generate_missing_normals = true;
//
//	ufbx_scene *scene = ufbx_load_file(filename, &opts, &error);
//	if (!scene) {
//		std::cerr << "MESH::Mesh.cpp << Failed to read: " << path <<
//std::endl; 		return;
//	}
//
//	for (ufbx_node *node : scene->nodes) {
//		if (!node->mesh) continue;
//
//		ufbx_mesh* mesh = node->mesh;
//
//		for (size_t face_index = 0; face_index < msh->num_faces;
//face_index++) { 			ufbx_face face = mesh->faces[face_index];
//
//			uint32_t tri_indices[128];
//			size_t num_tris = ufbx_triangulate_face(tri_indices, 128,
//mesh, face);
//
//			for (size_t i = 0; i < num_tris; i++) {
//				uint32_t index = tri_indices[i];
//
//				Vertex v = { };
//
//				// construct triangle
//
//				// Position
//				ufbx_vec3 pos = mesh->vertices[index];
//				v.pos = glm::vec3(pos.x, pos.y, pos.z);
//
//				v.color = {
//					glm::vec3(0.f) // Full white
//				};
//
//				// Normals
//				ufbx_vec3 norm =
//ufbx_get_vertex_vec3(&mesh->vertex_normal, index); 				v.normal =
//glm::vec3(norm.x, norm.y, norm.z);
//
//				vertices.push_back(v);
//			}
//		}
//	}
//
//	ufbx_free_scene(scene);
// }

// void Mesh::InitReadFbx() {
//	std::cout << "TODO: Implement\n";
// }

void Mesh::GetObjFileInformation(const tinyobj::ObjReader &reader) {
    materials = reader.GetMaterials();
    shapes = reader.GetShapes();
    attrib = reader.GetAttrib();
}

void Mesh::InitReadObj() {
    for (const auto &s: shapes) {
        for (const auto &idx: s.mesh.indices) {
            Vertex v = {};

            v.pos = {
                attrib.vertices[3 * idx.vertex_index + 0],
                attrib.vertices[3 * idx.vertex_index + 1],
                attrib.vertices[3 * idx.vertex_index + 2]
            };

            v.color = objectColor;

            if (idx.normal_index > 0) {
                v.normal = {
                    attrib.normals[3 * idx.normal_index + 0],
                    attrib.normals[3 * idx.normal_index + 1],
                    attrib.normals[3 * idx.normal_index + 2]
                };
            } else {
                std::cerr << "Object got no normals" << std::endl;
            }

            if (idx.texcoord_index > 0) {
                v.texCoords = {
                    attrib.texcoords[2 * idx.texcoord_index + 0],
                    attrib.texcoords[2 * idx.texcoord_index + 1]
                };
            } else {
                std::cerr << "Object got no texcoords" << std::endl;
            }

            vertices.push_back(v);
            indices.push_back(indices.size());
            countOfVertices += 1;
        }
    }
}

void Mesh::CreateTexture(const std::string &texturePath) {
    texture = std::make_unique<Texture>(texturePath);
}

// TODO fix this shit
void Mesh::GetNormals() {
    for (int i = 0; i < indices.size(); i++) {
        Vertex &v0 = vertices[indices[i]];
        Vertex &v1 = vertices[indices[i + 1]];
        Vertex &v2 = vertices[indices[i + 2]];

        glm::vec3 edge1 = v1.pos - v0.pos;
        glm::vec3 edge2 = v2.pos - v0.pos;

        glm::vec3 faceNormal = glm::normalize(glm::cross(edge1, edge2));

        v0.normal += faceNormal;
        v1.normal += faceNormal;
        v2.normal += faceNormal;
    }

    for (auto &v: vertices) {
        if (glm::length(v.normal) > 0.0001f) {
            v.normal = glm::normalize(v.normal);
        }
    }
}

void Mesh::BindBuffers() {
    vao = std::make_unique<VAO>();
    vbo = std::make_unique<VBO>(vertices);
    ebo = std::make_unique<EBO>(indices);

    vao->Bind();
    vbo->Bind();
    ebo->Bind();

    vao->LinkAttrib(vbo.get(), 0, 3, GL_FLOAT, sizeof(Vertex),
                    (void *) 0); // Position
    vao->LinkAttrib(vbo.get(), 1, 3, GL_FLOAT, sizeof(Vertex),
                    (void *) offsetof(Vertex, color)); // Color
    vao->LinkAttrib(vbo.get(), 2, 3, GL_FLOAT, sizeof(Vertex),
                    (void *) offsetof(Vertex, normal)); // Normals
    vao->LinkAttrib(vbo.get(), 3, 2, GL_FLOAT, sizeof(Vertex),
                    (void *) offsetof(Vertex, texCoords)); // texCoords
}

void Mesh::UpdateModelMatrix() {
    modelMatrix = translationMatrix * rotationMatrix * scaleMatrix;
    GLuint modelLoc = glGetUniformLocation(shader->GetProgram(), "model");
    glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(modelMatrix));
}

void Mesh::Draw() {
    if (texture)
        texture->Bind();
    shader->Activate();
    UpdateModelMatrix();

    vao->Bind();
    vbo->Bind();

    static float angle = 0.f;

    // glm::mat4 rotation = glm::mat4(1.f);
    // rotation = glm::rotate(rotation, glm::radians(angle), glm::vec3(1.f, 1.f,
    // 0.f)); angle += 1.1f; SetRotation(rotation);

    if (!indices.empty()) {
        ebo->Bind();
        glDrawElements(GL_TRIANGLES, indices.size(), GL_UNSIGNED_INT, 0);
        ebo->UnBind();
    } else {
        glDrawArrays(GL_TRIANGLES, 0, countOfVertices);
    }

    vao->UnBind();
    vbo->UnBind();
    if (texture)
        texture->UnBind();
}

Mesh::~Mesh() {
    vao->Delete();
    vbo->Delete();
    ebo->Delete();

    if (texture)
        texture->Delete();
}
