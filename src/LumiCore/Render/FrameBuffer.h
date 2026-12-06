#pragma once

namespace LumiCore::Render
{

  class FrameBufferObject
  {
  public:
    FrameBufferObject();
    ~FrameBufferObject() = default;

    void CleanUp();
    void Initialie();

    void Bind();
    void UnBind();

    unsigned int GetFrameBuffer() const;
    unsigned int GetColorTexture() const;
    unsigned int GetRenderObject() const;

    int GetWidth() const;
    int GetHeight() const;


    void Resize(const int width, const int heigth);

  private:
    int m_width, m_height;


    // Defaults to 0 as it is initialized.
    unsigned int m_frameBuffer = 0, m_renderObject = 0, m_colorBufferTexture = 0;
  };


} // namespace LumiCore::Render

