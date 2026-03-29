#pragma once

// ─────────────────────────────────────────────
//  pipe_channel.h
//  Concrete IPC over UNIX pipes.
//
//  Each channel wraps ONE read fd and ONE write fd.
//  The dispatcher holds one PipeChannel per child
//  process (user or service).
//
//  Setup (in main.cpp, before fork):
//
//    int user_to_disp[2], disp_to_user[2];
//    pipe(user_to_disp);
//    pipe(disp_to_user);
//
//    // In parent (dispatcher):
//    PipeChannel disp_side(user_to_disp[0], disp_to_user[1]);
//
//    // In child (user process):
//    PipeChannel user_side(disp_to_user[0], user_to_disp[1]);
//
//  Wire protocol: 4-byte length prefix (big-endian) + payload bytes.
//  Do NOT change the protocol — all three teammates depend on it.
// ─────────────────────────────────────────────

#include "ipc_channel.h"

class PipeChannel : public IPCChannel {
private:
    int  read_fd;
    int  write_fd;
    bool open;

    // ── Low-level helpers ────────────────────
    // Write exactly `n` bytes from `buf` to write_fd.
    // Returns true on success. Handles EINTR internally.
    bool write_all(const char* buf, int n);

    // Read exactly `n` bytes into `buf` from read_fd.
    // Returns true on success, false on EOF or error.
    bool read_all(char* buf, int n);

public:
    // Construct with an already-open read fd and write fd.
    PipeChannel(int read_fd, int write_fd);

    bool send_message(const Message& msg) override;
    bool receive_message(Message& msg) override;

    bool is_open() const override;
    void close_channel() override;

    // Accessors (used by main.cpp to close unused ends after fork).
    int get_read_fd()  const { return read_fd;  }
    int get_write_fd() const { return write_fd; }
};
