#pragma once
#include <cstdint>
#include <cstring>

namespace velovoice {

class AudioBuffer {
public:
    static constexpr int BUFFER_SIZE = 4096;

    AudioBuffer() : m_write_pos(0), m_read_pos(0) {
        memset(m_buffer, 0, sizeof(m_buffer));
    }

    void Reset() {
        m_write_pos = 0;
        m_read_pos = 0;
    }

    void WriteSamples(const int16_t* samples, size_t count) {
        for (size_t i = 0; i < count && m_write_pos < BUFFER_SIZE * 2; i++) {
            m_buffer[m_write_pos++] = samples[i];
        }
    }

    bool HasData() const { return m_read_pos < m_write_pos; }

    const int16_t* GetReadPointer(size_t* out_count) const {
        if (out_count) *out_count = m_write_pos - m_read_pos;
        return m_buffer + m_read_pos;
    }

    void AdvanceRead(size_t count) {
        m_read_pos += count;
        if (m_read_pos >= m_write_pos) {
            m_read_pos = 0;
            m_write_pos = 0;
        }
    }

private:
    int16_t m_buffer[BUFFER_SIZE * 2];
    size_t m_write_pos;
    size_t m_read_pos;
};

} // namespace velovoice
