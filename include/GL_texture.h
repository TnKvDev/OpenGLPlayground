#ifndef TEXTURE_H
#define TEXTURE_H

#include <glad/glad.h>
#include <iostream>
#include <string>

class Texture {
  public:
    GLuint handle;
    Texture(const std::string& pathToTex);

    void Bind();
    void UnBind();

    void Delete();
  private:
};

#endif // TEXTURE_H
