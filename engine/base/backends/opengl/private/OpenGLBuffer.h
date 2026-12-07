
#pragma once
#include <engine/graphics/Buffer.h>
#include <glad/gl.h>


class OpenGLBuffer : public Buffer {
    public:
        explicit OpenGLBuffer(const GLuint id);
        ~OpenGLBuffer() override;
        void set_name(std::string const& name) override;
        void set_name(std::string_view name) override;
        void allocate(std::size_t size, GLenum flags) override;
        void upload(std::size_t size, void const* data, GLenum usage) override;
        void upload_subdata(std::size_t size, std::size_t offset, void const* data) override;
        size_t size() override;
        [[nodiscard]] uint32_t get_id() const override;
    private:

        GLuint m_id;
        bool deleted = false;
};
