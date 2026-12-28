/*
 * geometryrender.h
 *
 * Workshop 1
 * Computer Graphics course
 * Dept of Computing Science, Umea University
 * Niclas Borlin, niclas.borlin@cs.umu.se
 *
 * Adapted from code by Stefan Johansson, stefanj@cs.umu.se
 */
#pragma once

#include <vector>
#include <memory>
#include <filesystem>
#include "openglwindow.h"
#include "shaderprogram.h"
#include "trimesh.h"

std::ostream& operator<<(std::ostream& os, const glm::mat4& m);

class GeometryRender : public OpenGLWindow {
public:
    GeometryRender(const GlfwContext &ctx, std::filesystem::path shaderDir,
	std::filesystem::path modelDir, std::string title, int width, int height,
	bool verbose = false);    
    ~GeometryRender() override;
    
    void initialize();
    virtual void display() override;

    void setGeometry(std::vector<glm::vec3> vertices, std::vector<glm::vec3> normals,
	std::vector<unsigned int> indices);
    void sendGeometry(void);

    void setModelMatrix(glm::mat4 M) { m_modelMat = M; }
    
    void setViewMatrix(glm::mat4 V) { m_viewMat = V; }
    
    void setProjMatrix(glm::mat4 P) { m_projMat = P; }

    void sendMatrices(void) {
	_sendModelMatrix();
	_sendViewMatrix();
	_sendProjMatrix();
    }
private:
    // Created in initialize(); null until then
    std::unique_ptr<ShaderProgram> m_shader;
    std::filesystem::path m_shaderDir;    
    std::filesystem::path m_modelDir;    

    // OpenGL buffers
    // handles to 
    GLuint m_vao = 0;
    GLuint m_vBuffer = 0;
    GLuint m_iBuffer = 0;

    // Geometry data
    std::vector<glm::vec3> m_vertices;
    std::vector<glm::vec3> m_normals;
    std::vector<unsigned int> m_indices;

    // Initialize the model, view, and projection matrices to the identity
    glm::mat4 m_modelMat = glm::mat4(1.0f);
    glm::mat4 m_viewMat = glm::mat4(1.0f);
    glm::mat4 m_projMat = glm::mat4(1.0f);

    void _sendModelMatrix(void);
    
    void _sendViewMatrix(void);
    
    void _sendProjMatrix(void);
    
    void initGeometry(void);
    // Function to be called when a key is pressed
    virtual void actOnKey(int key, int scancode, int action, int mods);

    void loadObj(const std::string modelName);
};
