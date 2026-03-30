#include "pipe_channel.h"
#include "../common/serializer.h"
#include <unistd.h>
#include <arpa/inet.h>   // htonl / ntohl
#include <cerrno>
#include <cstdint>
#include <vector>

PipeChannel::PipeChannel(int rfd, int wfd)
    : read_fd(rfd), write_fd(wfd), open(true) {}

bool PipeChannel::write_all(const char* buf, int n) {
    int written = 0;
    while (written < n) {
        const ssize_t rc = write(write_fd, buf + written, static_cast<size_t>(n - written));
        if (rc < 0) {
            if (errno == EINTR) {
                continue;
            }
            return false;
        }
        written += static_cast<int>(rc);
    }
    return true;
}

bool PipeChannel::read_all(char* buf, int n) {
    int read_total = 0;
    while (read_total < n) {
        const ssize_t rc = read(read_fd, buf + read_total, static_cast<size_t>(n - read_total));
        if (rc == 0) {
            return false;
        }
        if (rc < 0) {
            if (errno == EINTR) {
                continue;
            }
            return false;
        }
        read_total += static_cast<int>(rc);
    }
    return true;
}

bool PipeChannel::send_message(const Message& msg) {
    if (!open) {
        return false;
    }

    const std::string payload = Serializer::serialize_message(msg);
    const uint32_t len = static_cast<uint32_t>(payload.size());
    const uint32_t net_len = htonl(len);

    if (!write_all(reinterpret_cast<const char*>(&net_len), static_cast<int>(sizeof(net_len)))) {
        open = false;
        return false;
    }

    if (len == 0) {
        return true;
    }

    if (!write_all(payload.data(), static_cast<int>(len))) {
        open = false;
        return false;
    }

    return true;
}

bool PipeChannel::receive_message(Message& msg) {
    if (!open) {
        return false;
    }

    uint32_t net_len = 0;
    if (!read_all(reinterpret_cast<char*>(&net_len), static_cast<int>(sizeof(net_len)))) {
        open = false;
        return false;
    }

    const uint32_t len = ntohl(net_len);
    std::vector<char> buffer(len);
    if (len > 0 && !read_all(buffer.data(), static_cast<int>(len))) {
        open = false;
        return false;
    }

    msg = Serializer::deserialize_message(std::string(buffer.begin(), buffer.end()));
    return true;
}

bool PipeChannel::is_open() const {
    return open;
}

void PipeChannel::close_channel() {
    if (!open) {
        return;
    }

    const int current_read_fd = read_fd;
    const int current_write_fd = write_fd;

    if (current_read_fd >= 0) {
        close(current_read_fd);
    }

    if (current_write_fd >= 0 && current_write_fd != current_read_fd) {
        close(current_write_fd);
    }

    read_fd = -1;
    write_fd = -1;
    open = false;
}
