#pragma once

#include <string>
#include <vector>

class PipeChannel;

namespace FifoUserChannel {

std::string base_dir();
std::string user_to_dispatcher_path(int user_id);
std::string dispatcher_to_user_path(int user_id);

// Create FIFO files for all provided user IDs (idempotent).
bool ensure_fifos(const std::vector<int>& user_ids);

// Remove FIFO files for all provided user IDs (best effort).
void cleanup_fifos(const std::vector<int>& user_ids);

// Open dispatcher-side channel for a user.
// Open order is read-first then write to complement user client open order.
PipeChannel* open_dispatcher_channel(int user_id);

// Open user-side channel for a user.
// Open order is write-first then read to avoid startup deadlock.
PipeChannel* open_user_channel(int user_id);

} // namespace FifoUserChannel
