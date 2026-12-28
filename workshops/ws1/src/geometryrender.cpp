/*
 * Workshop 1
 * Computer Graphics course
 * Dept of Computing Science, Umea University
 * Niclas Borlin, niclas.borlin@cs.umu.se
 *
 * Adapted from code by Stefan Johansson, stefanj@cs.umu.se
 */

#include <stdexcept>
#include <ctype.h>
#include "geometryrender.h"
#include "transforms.h"
#include <glm/gtx/component_wise.hpp>
#include "sphere.h"

std::ostream& operator<<(std::ostream& os, const glm::mat4& m)
{
    std::streamsize w = os.width();
 
    for (int r = 1; r <= 4; ++r) {
	for (int c = 1; c <= 4; ++c)
	    os << std::setw(w) << at(m, r, c);
	os << '\n';
    }
    return os;
}

// Store shaderDir and call parent constructor with the rest
GeometryRender::GeometryRender(const GlfwContext &ctx,
                               std::filesystem::path shaderDir,
                               std::filesystem::path modelDir,
                               std::string title, int width, int height,
                               bool verbose)
    : OpenGLWindow(ctx, std::move(title), width, height, verbose),
      m_shaderDir(std::move(shaderDir)),
      m_modelDir(std::move(modelDir))
{
}

GeometryRender::~GeometryRender()
{
    makeCurrent();                       // delete in the right context
    glDeleteVertexArrays(1, &m_vao);       // deleting 0 is silently ignored
    glDeleteBuffers(1, &m_vBuffer);
    glDeleteBuffers(1, &m_iBuffer);
}

// Initialize OpenGL
void GeometryRender::initialize()
{
    makeCurrent();
    
    // Enable depth test. Needed for 3D data only.
    glEnable(GL_DEPTH_TEST);

    // Create a new ShaderProgram and store it in the shader member.
    // Destroys any old ShaderProgram object.
    m_shader.reset(new ShaderProgram(*this, m_shaderDir, "vshader.glsl", "fshader.glsl",
	    m_verbose));

    // Load the source code for the shaders. Will throw an exception
    // if either file does not exist.
    m_shader->loadSources();
    // Compile and link the shaders. Will throw an exception for failure.
    m_shader->compileShaders();

    // Load the vertex data
    initGeometry();
    // Send the geometry to the graphics driver
    sendGeometry();

    // Set M(1,1) = 2.0
    //at(m_modelMat, 1, 1) = 2.0;
    // Set M(2,4) = 0.5
    //at(m_modelMat, 2, 4) = 0.5;
    //std::cout << std::fixed << std::setprecision(2) << std::setw(8)
    //	     << m_modelMat << std::endl;

    sendMatrices();
}

void GeometryRender::_sendModelMatrix(void)
{
    // Transfer the Model matrix
    m_shader->setUniform("M", m_modelMat, GL_FALSE);
}

void GeometryRender::_sendViewMatrix(void)
{
    // Transfer the View matrix
    m_shader->setUniform("V", m_viewMat, GL_FALSE);
}

void GeometryRender::_sendProjMatrix(void)
{
    // Transfer the Projection matrix
    m_shader->setUniform("P", m_projMat, GL_FALSE);
}

void GeometryRender::sendGeometry(void)
{
    // Replace the buffer objects. Deleting name 0 is silently ignore,
    // so this also works the first time.
    glDeleteBuffers(1, &m_vBuffer);
    glDeleteBuffers(1, &m_iBuffer);

    // Create OpenGL buffer objects. Each object is initialized into
    // an empty, valid state with no GPU memory connected.
    // Each object is known via an object handle (an integer).

    // m_vBuffer will be used as a VBO (Vertex Buffer Object) and
    // store the vertex data.
    glCreateBuffers(1, &m_vBuffer);
    // m_iBuffer will be used as an EBO (Element Buffer Object) and
    // store indices into the VBO.
    glCreateBuffers(1, &m_iBuffer);
    
    // Allocate storage to the VBO and EBO in the GPU driver and copy
    // data from the CPU. The driver is responsible for how and when
    // to transfer the data to the GPU. Flags 0 means the content can
    // never be modified from the CPU.
    //
    // Since the data is copied to the driver, vertices and indices
    // may be freed after these calls.
    glNamedBufferStorage(m_vBuffer, m_vertices.size() * sizeof(glm::vec3),
	m_vertices.data(), 0);
    glNamedBufferStorage(m_iBuffer, m_indices.size() * sizeof(unsigned int),
	m_indices.data(), 0);

    // This example only has one data buffer; use index 0 for it. If
    // we, e.g., had vertices stored in one buffer and color in
    // another, we would use different binding sites (indices) for
    // each. The bindingIndex is the "input" to the VAO.
    const GLuint bindingIndex = 0;
    
    // The attribIndex is the "output" of the VAO and is the input to
    // the vertex shader
    //
    // This example only has one attribute; vPosition that will
    // receive the position data. Other examples may have color,
    // normals, etc.
    GLint attribIndex = m_shader->attributeLocation("vPosition");

    if (attribIndex < 0) {
        throw std::runtime_error("Could not get attribute index of vPosition");
    }
    
    if (m_vao == 0) {
	// Create an empty VAO (Vertex Array Object) that will store the
	// "plumbing diagram" of how to get the vertex data to the vertex
	// processor on the GPU.
	glCreateVertexArrays(1, &m_vao);

	// The attribute named vPosition of this VAO should get its data
	// from the buffer attached to binding site 0.
	glVertexArrayAttribBinding(m_vao, attribIndex, bindingIndex);

	// Attribute 0 has 2 components each of type GL_FLOAT, not to be
	// normalized (GL_FALSE). It starts at byte offset 0 within each
	// vertex.
	glVertexArrayAttribFormat(m_vao, attribIndex, 3, GL_FLOAT, GL_FALSE, 0);
    }
    
    // Specify the data layout for binding site 0 of this VAO; where
    // does the raw data come from? The buffer (m_vBuffer), the start
    // offset (0), and the stride (sizeof(Vec2)), i.e., the number of
    // bytes between consecutive vertices.
    glVertexArrayVertexBuffer(m_vao, bindingIndex, m_vBuffer, 0, sizeof(glm::vec3));

    // Specify the element buffer for the VAO. It supplies the vertex
    // numbers for indexed draws. The grouping, usage, and type of the
    // elements in m_iBuffer is specified when calling glDrawElements().
    glVertexArrayElementBuffer(m_vao, m_iBuffer);

    // Turn on the use of this attribute. Otherwise, the vertex shader
    // would never see it.
    glEnableVertexArrayAttrib(m_vao, attribIndex);
}

void GeometryRender::setGeometry(std::vector<glm::vec3> vertices, std::vector<glm::vec3> normals,
                                 std::vector<unsigned int> indices)
{
    m_vertices = vertices;
    m_normals = normals;
    m_indices = indices;
}

void GeometryRender::initGeometry(void)
{
    Sphere s;
    s.make_sphere(4);

    auto v = s.vertices();
    auto n = s.normals();
    auto ix = s.indices();

    if (m_verbose) {
	for (std::size_t i = 0; i < v.size(); i++) {
	    std::cout << "v[" << i << "] = (";
	    std::cout << std::setw(6) << std::fixed << std::setprecision(3) << v[i].x() << ",";
	    std::cout << std::setw(6) << std::fixed << std::setprecision(3) << v[i].y() << ",";
	    std::cout << std::setw(6) << std::fixed << std::setprecision(3) << v[i].z() << ")" << std::endl;
	}
	for (std::size_t i = 0; i < n.size(); i++) {
	    std::cout << "n[" << i << "] = (";
	    std::cout << std::setw(6) << std::fixed << std::setprecision(3) << n[i].x() << ",";
	    std::cout << std::setw(6) << std::fixed << std::setprecision(3) << n[i].y() << ",";
	    std::cout << std::setw(6) << std::fixed << std::setprecision(3) << n[i].z() << ")" << std::endl;
	}
	for (std::size_t i = 0; i < ix.size()/3; i++) {
	    std::cout << "tri[" << i << "] = (";
	    std::cout << std::setw(5) << std::fixed << ix[3 * i + 0] << ",";
	    std::cout << std::setw(5) << std::fixed << ix[3 * i + 1] << ",";
	    std::cout << std::setw(5) << std::fixed << ix[3 * i + 2] << ")" << std::endl;
	}
    }
    
    // Convert the Vec3 vectors to glm::vec3 vectors (can be done faster...)
    std::vector<glm::vec3> vv;
    vv.reserve(v.size());
    for (const auto& p : v) {
	vv.emplace_back(p.x(), p.y(), p.z());
    }    
    std::vector<glm::vec3> nn;
    nn.reserve(n.size());
    for (const auto& p : n) {
	nn.emplace_back(p.x(), p.y(), p.z());
    }
    // Set the geometry data
    setGeometry(vv, nn, ix);

    // Sphere has radius 1, i.e. size 2. Create model matrix that will
    // scale sphere to diameter 1 with lower left corner at the
    // origin.
    glm::mat4 S = scale(1 / 2.0);
    glm::mat4 T = translate(glm::vec3(1,1,1));

    glm::mat4 M = S * T;
    std::cout << std::fixed << std::setw(8) << std::setprecision(3) << M << std::endl;

    setModelMatrix(M);
}

// Render object
void GeometryRender::display()
{
    if (!m_shader)
        throw std::logic_error("GeometryRender::initialize() must "
		"be called before display()");

    // Make the correct context current.
    makeCurrent();

    // Fill color and depth buffers with the "clear" values.
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    // Select shader program and plumbing (VAO) to use.
    m_shader->use();
    glBindVertexArray(m_vao);

    // Draw primitives as triangles (GL_TRIANGLES). Read
    // indices.size() indices in total, i.e., indices.size()/3
    // triangles. The indices are of type GL_UNSIGNED_INT and are read
    // from the element buffer of the currently bound VAO, starting at
    // byte offset 0.
    const size_t byteOffset = 0 * sizeof(unsigned int);

    glDrawElements(GL_TRIANGLES, static_cast<GLsizei>(m_indices.size()),
	GL_UNSIGNED_INT, BUFFER_OFFSET(byteOffset));

    // Unbind the VAO and program to make failures loud.
    glBindVertexArray(0);
    glUseProgram(0);

}

void GeometryRender::loadObj(const std::string modelName)
{
    std::filesystem::path modelDir = "ws1/models";
    std::filesystem::path modelPath = modelDir / modelName;

    TriMesh obj;

    obj.load(modelPath, modelDir, false, true);

    glm::vec3 min = obj.minPt();
    glm::vec3 max = obj.maxPt();
    glm::vec3 sz = max - min;
    float largest = glm::compMax(sz);
    
    std::cout << glm::to_string(min) << std::endl;
    std::cout << glm::to_string(max) << std::endl;
    std::cout << glm::to_string(sz) << std::endl;
    std::cout << largest << std::endl;

    glm::mat4 S = scale(1 / largest);

    std::cout << std::fixed << std::setw(8) << std::setprecision(3) << S << std::endl;

    glm::mat4 T = translate(-min);
    
    std::cout << std::fixed << std::setw(8) << std::setprecision(3) << T << std::endl;

    //glm::mat4 M = translate(glm::vec3(-0.5f,-0.5f, 0))*S*T;
    glm::mat4 M = S*T;
    
    std::cout << std::fixed << std::setw(8) << std::setprecision(3) << M << std::endl;

    setGeometry(obj.getPositions(), obj.getNormals(), obj.getIndices());
    sendGeometry();
    setModelMatrix(M);
    sendMatrices();
}

void GeometryRender::actOnKey(int key, int scancode, int action, int mods)
{
    std::cout << "GeometryRender::actOnKey: key, scancode, action, mods: "
	      << key << ", "
	      << scancode << ", "
	      << action << ", "
	      << mods << std::endl;

    // Ignore auto-repeat
    if (action == GLFW_REPEAT)
	return;

    switch (key) {
    case GLFW_KEY_UP:
	if (action == GLFW_PRESS) {
	    // Rotate 10 degrees about the x axis
	    glm::mat4 R = rotatex(glm::radians(10.0f));
	    setModelMatrix(R * m_modelMat);
	    sendMatrices();
	    display();
	    
	}
	break;
    case GLFW_KEY_DOWN:
	if (action == GLFW_PRESS) {
	    // Rotate -10 degrees about the x axis
	    glm::mat4 R = rotatex(glm::radians(-10.0f));
	    setModelMatrix(R * m_modelMat);
	    sendMatrices();
	    display();
	    
	}
	break;
    case GLFW_KEY_LEFT:
	if (action == GLFW_PRESS) {
	    if (mods & GLFW_MOD_CONTROL) {
		// Rotate 10 degrees about the z axis
		glm::mat4 R = rotatez(glm::radians(10.0f));
		setModelMatrix(R * m_modelMat);
		sendMatrices();
		display();
	    } else {
		// Rotate 10 degrees about the y axis
		glm::mat4 R = rotatey(glm::radians(10.0f));
		setModelMatrix(R * m_modelMat);
		sendMatrices();
		display();
	    }
	}
	break;
    case GLFW_KEY_RIGHT:
	if (action == GLFW_PRESS) {
	    if (mods & GLFW_MOD_CONTROL) {
		// Rotate -10 degrees about the z axis
		glm::mat4 R = rotatez(glm::radians(-10.0f));
		setModelMatrix(R * m_modelMat);
		sendMatrices();
		display();
	    } else {
		// Rotate -10 degrees about the y axis
		glm::mat4 R = rotatey(glm::radians(-10.0f));
		setModelMatrix(R * m_modelMat);
		sendMatrices();
		display();
	    }
	}
	break;
    case GLFW_KEY_I:
	if (action == GLFW_PRESS) {
	    // Up by 0.1 units
	    glm::mat4 T = translate(0, 0.1f, 0);
	    setModelMatrix(T * m_modelMat);
	    sendMatrices();
	    display();
	}
	break;
    case GLFW_KEY_K:
	if (action == GLFW_PRESS) {
	    // Down by 0.1 units
	    glm::mat4 T = translate(0, -0.1f, 0);
	    setModelMatrix(T * m_modelMat);
	    sendMatrices();
	    display();
	}
	break;
    case GLFW_KEY_J:
	if (action == GLFW_PRESS) {
	    // Left by 0.1 units
	    glm::mat4 T = translate(-0.1f, 0, 0);
	    setModelMatrix(T * m_modelMat);
	    sendMatrices();
	    display();
	}
	break;
    case GLFW_KEY_L:
	if (action == GLFW_PRESS) {
	    // Right by 0.1 units
	    glm::mat4 T = translate(0.1f, 0, 0);
	    setModelMatrix(T * m_modelMat);
	    sendMatrices();
	    display();
	}
	break;
    case GLFW_KEY_U:
	if (action == GLFW_PRESS) {
	    // Forward by 0.1 units
	    glm::mat4 T = translate(0, 0, 0.1f);
	    setModelMatrix(T * m_modelMat);
	    sendMatrices();
	    display();
	}
	break;
    case GLFW_KEY_M:
	if (action == GLFW_PRESS) {
	    // Backward by 0.1 units
	    glm::mat4 T = translate(0, 0, -0.1f);
	    setModelMatrix(T * m_modelMat);
	    sendMatrices();
	    display();
	}
	break;
    case GLFW_KEY_O:
	if (action == GLFW_PRESS) {
	    // Reset to initial geometry just to verify
	    printf("Please input model file name: ");
	    const int bufSize = 80;
	    char buf[bufSize];
	    fgets(buf, bufSize, stdin);
	    // Ensure null termination
	    buf[bufSize-1] = '\0';
	    int n = strlen(buf);
	    // Remove trailing newline
	    while (n > 0 && iscntrl(buf[n - 1])) {
		buf[n - 1] = '\0';
		n--;
	    }
	    try {
		loadObj(buf);
		display();
	    } catch (const std::exception& e) {
		// Well-behaved exception
		std::cerr << "Exception: what(): " << e.what() << std::endl;
		std::cout << "Abnormal exit." << std::endl;
	    }
	}
    }
}

