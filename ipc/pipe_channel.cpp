#include "pipe_channel.h"
#include "../common/serializer.h"
#include <unistd.h>
#include <arpa/inet.h>   // htonl / ntohl
#include <cstring>
#include <cerrno>

// ─────────────────────────────────────────────
//  Wire protocol reminder:
//  [uint32_t length, big-endian][payload bytes]
//
//  send_message:
//    1. Serialize msg → std::string payload
//    2. Write 4-byte length (htonl)
//    3. Write payload bytes
//
//  receive_message:
//    1. Read 4 bytes → length (ntohl)
//    2. Read exactly `length` bytes → payload string
//    3. Deserialize → Message
// ─────────────────────────────────────────────

PipeChannel::PipeChannel(int rfd, int wfd)
    : read_fd(rfd), write_fd(wfd), open(true) {}

bool PipeChannel::write_all(const char* buf, int n) {
    // TODO: loop calling write() until all n bytes are sent.
    // Handle EINTR (retry), treat any other error as fatal (return false).
    return false;
}

bool PipeChannel::read_all(char* buf, int n) {
    // TODO: loop calling read() until all n bytes are received.
    // Return false on EOF (read returns 0) or error.
    // Handle EINTR (retry).
    return false;
}

bool PipeChannel::send_message(const Message& msg) {
    // TODO:
    // 1. std::string payload = Serializer::serialize_message(msg);
    // 2. uint32_t net_len = htonl((uint32_t)payload.size());
    // 3. write_all((char*)&net_len, 4)
    // 4. write_all(payload.data(), payload.size())
    return false;
}

bool PipeChannel::receive_message(Message& msg) {
    // TODO:
    // 1. Read 4 bytes into net_len.
    // 2. uint32_t len = ntohl(net_len);
    // 3. Allocate buffer of size len, read_all into it.
    // 4. msg = Serializer::deserialize_message(std::string(buf, len));
    return false;
}

bool PipeChannel::is_open() const {
    return open;
}

void PipeChannel::close_channel() {
    // TODO: close read_fd and write_fd if open, set open = false
}
