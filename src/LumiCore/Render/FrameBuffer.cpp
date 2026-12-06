#include "FrameBuffer.h"

#include "../EngineSettings.h"
#include "../logger/Logger.h"

#include <glad/glad.h>

namespace LumiCore::Render
{
  FrameBufferObject::FrameBufferObject()
  {
    m_width = LumiEngine::windowWidth;
    m_height = LumiEngine::windowHeight;
  }

  void FrameBufferObject::CleanUp()
  {
    if (m_frameBuffer) glDeleteFramebuffers(1, &m_frameBuffer);
    if (m_renderObject) glDeleteRenderbuffers(1, &m_renderObject);
    if (m_colorBufferTexture) glDeleteTextures(1, &m_colorBufferTexture);
  }

  void FrameBufferObject::Initialie()
  {
    // If when we rezise the frame buffer we need to clean up the old buffers
    if (m_frameBuffer) CleanUp();

    // Generate a frame buffer id
    glGenFramebuffers(1, &m_frameBuffer);

    // This binds our frame buffer so that all the read and write calls on the GPU will be written/read from this
    // frame buffer. To reset the frame buffer we can change the m_frameBuffer out to 0, this will set so we are writing
    // and reading in the default frame buffer. That is to say on the main viewport
    glBindFramebuffer(GL_FRAMEBUFFER, m_frameBuffer);

    // We can also bind a frame buffer to a specific read or write operations by binding a frame buffer to
    // `GL_READ_FRAMEBUFFER` or `GL_DRAW_FRAMEBUFFER`. So when we have bound a specif frame buffer to a read frame
    // buffer, we will only be able to read the pixel values from that bound frame buffer, in such as example with
    // `glReadPixels`.

    // If it did not successfully create a frame buffer, do something?
    // if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
    //{
    //  LOG_ERROR("Could not create a framebuffer");
    //}
    /**
     * For a frame buffer to be "complete" we have to complete the following requirements
     *
     *  - We have to attach at least one buffer (color, depth, or stencil buffer).
     *  - There should be at least one color attachment.
     *  - All attachments should be complete as well (reserved memory).
     *  - Each buffer should have the same number of samples (width x height).
     *
     */

    glGenTextures(1, &m_colorBufferTexture);
    glBindTexture(GL_TEXTURE_2D, m_colorBufferTexture);

    // Note that we are not adding any data to this texture, as we are going to add data our selves with the frame
    // buffer. And this is only for allocating the memory for the frame buffer, as it is one of the requirements for a
    // frame buffer.
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, m_width, m_height, 0, GL_RGB, GL_UNSIGNED_BYTE, nullptr);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    //////////////////////

    // After having generated the texture, we need then to bind the texutre to this frame buffer.
    /**
     * The arguments we are passing in is:
     * - target: frame buffer type are targeting (draw/write, read, both)
     * - attachment: the type of attachment we're going to attach, now it is attaching a color attachment. We can have
     * more color attachments.
     * - textarget: type of texture we are attaching.
     * - texture: the texture we want to use for this FBO
     * - level: the mipmap level. We have 0
     */
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, m_colorBufferTexture, 0);
    // To attach a different kind of attachment such as the depth or stencil texture, we need to specify the attachment
    // type with `GL_DEPTH_ATTACHMENT` for depth or `GL_STENCIL_ATTACHMENT`. NOTE: that if we are going to use the depth
    // or stencil attachment we also need to change the textures format and internalformat type, it should then be
    // `GL_DEPTH_COMPONENT` or `GL_STENCTIL_INDEX`.
    // We can also combine the Depth and stencil to a single texture as every 32 bit value in the texture would then
    // contain 24 bits of depth information and 8 bits of stencil information. To attach the depth and stencil buffer
    // as one texture we use `GL_DEPTH_STENCIL_ATTACHMENT` type and configure the correct textures format to match.


    //// Create RBO ////
    /**
     * Renderbuffer Objects (RBO) was introduced as a alternative for faster processing towards how we are using
     * textures. They both behave similar, that they both store array of bytes, integer, pixel. However, the thing with
     * renderbuffer is that they cannot be directly read from. As this will give OpenGL a few more memory optimizations
     * that can give more performance over textures for off screen rendering to a buffer.
     *
     * Renderbuffer objects store all render data directly into the buffer without conversion to texture specific
     * formats making them faster as a writable storage medium. It is NOT possible to read directly from a RBO, but is
     * it possible to get them via a slow process`glReadPixels`.
     *
     * Since rbo's are write-only they are often good for depth and stencil attachments, since most of the time we don't
     * need to read values from them directly, but do care about depth and stencil testing. We need the VALUEs for the
     * testing, but we DON'T need to sample these values.
     *
     * RBO's can be more efficient for use in off screen rendering projects, but is also important to notice when to
     * use renderbuffer objects and when to use textures.
     * A rule to follow is that if we DON'T NEED to `sample` data from a specific buffer we should use RBO, but if we
     * need to sample data (color, depth) we should use texture attachment instead.
     *
     */
    glGenRenderbuffers(1, &m_renderObject);
    glBindRenderbuffer(GL_RENDERBUFFER, m_renderObject);

    glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH24_STENCIL8, m_width, m_height);
    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_STENCIL_ATTACHMENT, GL_RENDERBUFFER, m_renderObject);

    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
    {
      LOG_ERROR("Could not create a framebuffer at RenderBufferObject");
    }

    // reset to default
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    glBindTexture(GL_TEXTURE_2D, 0);
    glBindRenderbuffer(GL_RENDERBUFFER, 0);
  }

  void FrameBufferObject::Bind()
  {
    glBindFramebuffer(GL_FRAMEBUFFER, m_frameBuffer);
    // glBindTexture(GL_TEXTURE_2D, m_colorBufferTexture);
    // glBindRenderbuffer(GL_RENDERBUFFER, m_renderObject);
  }

  void FrameBufferObject::UnBind()
  {
    // reset to default
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    // glBindTexture(GL_TEXTURE_2D, 0);
    // glBindRenderbuffer(GL_RENDERBUFFER, 0);
  }

  void FrameBufferObject::Resize(const int width, const int heigth)
  {
    m_width = width;
    m_height = heigth;
    Initialie();
  }


  unsigned int FrameBufferObject::GetFrameBuffer() const
  {
    return m_frameBuffer;
  }
  unsigned int FrameBufferObject::GetColorTexture() const
  {
    return m_colorBufferTexture;
  }
  unsigned int FrameBufferObject::GetRenderObject() const
  {
    return m_renderObject;
  }
  int FrameBufferObject::GetWidth() const
  {
    return m_width;
  }
  int FrameBufferObject::GetHeight() const
  {
    return m_height;
  }

} // namespace LumiCore::Render
