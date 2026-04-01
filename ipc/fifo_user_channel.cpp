#include "fifo_user_channel.h"

#include "pipe_channel.h"

#include <cerrno>
#include <fcntl.h>
#include <iostream>
#include <string>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>

namespace FifoUserChannel {

namespace {

bool ensure_dir_exists(const std::string& dir) {
    if (mkdir(dir.c_str(), 0777) == 0) {
        return true;
    }
    return errno == EEXIST;
}

bool ensure_fifo(const std::string& path) {
    if (mkfifo(path.c_str(), 0666) == 0) {
        return true;
    }
    return errno == EEXIST;
}

int open_or_fail(const std::string& path, int flags, const std::string& label) {
    const int fd = open(path.c_str(), flags);
    if (fd < 0) {
        std::cerr << "[FIFO] Failed to open " << label << " at " << path
                  << " errno=" << errno << "\n";
    }
    return fd;
}

} // namespace

std::string base_dir() {
    return "/tmp/os_final_ipc";
}

std::string user_to_dispatcher_path(int user_id) {
    return base_dir() + "/user" + std::to_string(user_id) + "_to_dispatcher.fifo";
}

std::string dispatcher_to_user_path(int user_id) {
    return base_dir() + "/dispatcher_to_user" + std::to_string(user_id) + ".fifo";
}

//creates 2 fifos each for all the users
bool ensure_fifos(const std::vector<int>& user_ids) {
    if (!ensure_dir_exists(base_dir())) {
        std::cerr << "[FIFO] Failed to create base directory: " << base_dir() << "\n";
        return false;
    }

    for (int user_id : user_ids) {
        if (!ensure_fifo(user_to_dispatcher_path(user_id))) {
            std::cerr << "[FIFO] Failed to create fifo: " << user_to_dispatcher_path(user_id) << "\n";
            return false;
        }
        if (!ensure_fifo(dispatcher_to_user_path(user_id))) {
            std::cerr << "[FIFO] Failed to create fifo: " << dispatcher_to_user_path(user_id) << "\n";
            return false;
        }
    }

    return true;
}

void cleanup_fifos(const std::vector<int>& user_ids) {
    for (int user_id : user_ids) {
        unlink(user_to_dispatcher_path(user_id).c_str());   //this is file name of the fifo, it unlinks that
        unlink(dispatcher_to_user_path(user_id).c_str());
    }
}

PipeChannel* open_dispatcher_channel(int user_id) {
    const std::string read_path = user_to_dispatcher_path(user_id);
    const std::string write_path = dispatcher_to_user_path(user_id);

    const int read_fd = open_or_fail(read_path, O_RDONLY, "dispatcher read fifo");
    if (read_fd < 0) {
        return nullptr;
    }

    const int write_fd = open_or_fail(write_path, O_WRONLY, "dispatcher write fifo");
    if (write_fd < 0) {
        close(read_fd);
        return nullptr;
    }

    return new PipeChannel(read_fd, write_fd);
}

PipeChannel* open_user_channel(int user_id) {
    const std::string write_path = user_to_dispatcher_path(user_id);
    const std::string read_path = dispatcher_to_user_path(user_id);

    const int write_fd = open_or_fail(write_path, O_WRONLY, "user write fifo");
    if (write_fd < 0) {
        return nullptr;
    }

    const int read_fd = open_or_fail(read_path, O_RDONLY, "user read fifo");
    if (read_fd < 0) {
        close(write_fd);
        return nullptr;
    }

    return new PipeChannel(read_fd, write_fd);
}

} // namespace FifoUserChannel
