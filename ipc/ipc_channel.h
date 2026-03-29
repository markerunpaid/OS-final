#pragma once

// ─────────────────────────────────────────────
//  ipc_channel.h
//  Abstract base class for all IPC transport.
//  The rest of the codebase depends only on
//  this interface — not on pipes or sockets.
//
//  PipeChannel (below) is the concrete implementation
//  you will use.  You could later add SocketChannel
//  without touching any other module.
//
//  Wire protocol (framed):
//    [4-byte big-endian length][payload bytes]
//  The length prefix lets receive_message know
//  exactly how many bytes to read.
// ─────────────────────────────────────────────

#include <string>
#include "../common/message.h"

class IPCChannel {
public:
    // Send a Message over the channel.
    // Returns true on success.
    virtual bool send_message(const Message& msg) = 0;

    // Block until a complete Message arrives.
    // Writes the result into `msg`.
    // Returns true on success, false on EOF or error.
    virtual bool receive_message(Message& msg) = 0;

    // Returns false once the channel has been closed
    // or the remote end has disconnected.
    virtual bool is_open() const = 0;

    // Cleanly shut down the channel.
    virtual void close_channel() = 0;

    virtual ~IPCChannel() = default;
};
