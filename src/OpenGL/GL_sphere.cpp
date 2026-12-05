#include "GL_sphere.h"
#include <math.h>
#define PI 3.141592653589793238f

Sphere::Sphere(Shader *shader, const std::string &texPath, GLfloat radius,
               GLint sectorCount, GLint stackCount, const glm::vec3 &c) {
    // include stuff
    this->objectColor = c; // Color
    this->radius = radius;
    this->sectorCount = sectorCount;
    this->stackCount = stackCount;
    this->shader = shader;

    GenerateRendererInfo();
    BindBuffers();
    if (!texPath.empty()) {
        CreateTexture(texPath);
    }
}

void Sphere::CreateTexture(const std::string &texPath) {
    texture = std::make_unique<Texture>(texPath);
}

void Sphere::BindBuffers() {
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

void Sphere::UpdateMatrix() {
    modelMatrix = translationMatrix * rotationMatrix * scaleMatrix;
    GLuint modelLoc = glGetUniformLocation(shader->GetProgram(), "model");
    glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(modelMatrix));
}

void Sphere::Draw() {
    if (texture)
        texture->Bind();
    shader->Activate();
    Sphere::UpdateMatrix();

    vao->Bind();
    vbo->Bind();
    ebo->Bind();

    glDrawElements(GL_TRIANGLES, indices.size(), GL_UNSIGNED_INT, 0);

    ebo->UnBind();
    vao->UnBind();
    vbo->UnBind();

    if (texture)
        texture->UnBind();
}

void Sphere::GenerateRendererInfo() {
    Vertex v = {};

    float xy = 0;
    float lengthInv = 1.0f;

    float sectorStep = 2 * PI / sectorCount;
    float stackStep = PI / stackCount;
    float sectorAngle = 0, stackAngle = 0;

    for (int i = 0; i <= stackCount; i++) {
        stackAngle = PI / 2 - i * stackStep;
        xy = radius * cosf(stackAngle);
        v.pos.z = radius * sinf(stackAngle);

        for (int j = 0; j <= sectorCount; j++) {
            sectorAngle = j * sectorStep;

            // Vertex position
            v.pos.x = xy * cosf(sectorAngle);
            v.pos.y = xy * sinf(sectorAngle);

            v.color = this->objectColor;

            // normalized vertex
            v.normal.x = v.pos.x * lengthInv;
            v.normal.y = v.pos.y * lengthInv;
            v.normal.z = v.pos.z * lengthInv;

            v.texCoords.s = (float) j / sectorCount;
            v.texCoords.t = (float) i / stackCount;

            vertices.push_back(v);
        }
    }

    int k1 = 0, k2 = 0;
    for (int i = 0; i < stackCount; i++) {
        k1 = i * (sectorCount + 1);
        k2 = k1 + sectorCount + 1;

        for (int j = 0; j < sectorCount; j++, k1++, k2++) {
            if (i != 0) {
                indices.push_back(k1);
                indices.push_back(k2);
                indices.push_back(k1 + 1);
            }

            if (i != (stackCount - 1)) {
                indices.push_back(k1 + 1);
                indices.push_back(k2);
                indices.push_back(k2 + 1);
            }

            lineIndices.push_back(k1);
            lineIndices.push_back(k2);

            if (i != 0) // horizontal lines except 1st stack, k1 => k+1
            {
                lineIndices.push_back(k1);
                lineIndices.push_back(k1 + 1);
            }
        }
    }
}
