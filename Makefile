CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -g \
           -I. \
           -Icommon -Igraph -Iauth -Iregistry \
           -Ischeduler -Iipc -Idispatcher \
           -Iservices -Iusers -Istorage

.RECIPEPREFIX := >

# -- Source files -------------------------------------------------
SRCS = main.cpp \
       common/utils.cpp \
       common/serializer.cpp \
       common/command.cpp \
       graph/graph_manager.cpp \
       auth/permission_manager.cpp \
       registry/service_registry.cpp \
       scheduler/scheduler.cpp \
       ipc/pipe_channel.cpp \
       ipc/fifo_user_channel.cpp \
       dispatcher/dispatcher.cpp \
       services/service_node.cpp \
       services/factorial_service.cpp \
       services/fibonacci_service.cpp \
       services/prime_service.cpp \
       users/user_node.cpp \
       storage/logger.cpp

OBJS = $(SRCS:.cpp=.o)
TARGET = platform
USER_TARGET = user_client

USER_SRCS = users/user_main.cpp \
            users/user_node.cpp \
            common/utils.cpp \
            common/serializer.cpp \
            ipc/pipe_channel.cpp \
            ipc/fifo_user_channel.cpp

USER_OBJS = $(USER_SRCS:.cpp=.o)

# -- Build rules --------------------------------------------------
all: $(TARGET) $(USER_TARGET)

$(TARGET): $(OBJS)
>$(CXX) $(CXXFLAGS) -o $@ $^

$(USER_TARGET): $(USER_OBJS)
>$(CXX) $(CXXFLAGS) -o $@ $^

%.o: %.cpp
>$(CXX) $(CXXFLAGS) -c $< -o $@

# -- Utility targets ---------------------------------------------
clean:
>find . -name "*.o" -delete
>rm -f $(TARGET) $(USER_TARGET) platform.log

run: $(TARGET)
>./$(TARGET)

run_user: $(USER_TARGET)
>./$(USER_TARGET)

# Phase 1 smoke test: build only protocol + IPC,
# then run a minimal two-process pipe test.
test_ipc:
>$(CXX) $(CXXFLAGS) \
>    common/utils.cpp common/serializer.cpp \
>    ipc/pipe_channel.cpp \
>    scripts/test_ipc.cpp \
>    -o test_ipc && ./test_ipc

test_day3:
>$(CXX) $(CXXFLAGS) \
>    common/utils.cpp common/serializer.cpp common/command.cpp \
>    graph/graph_manager.cpp auth/permission_manager.cpp registry/service_registry.cpp \
>    scheduler/scheduler.cpp ipc/pipe_channel.cpp dispatcher/dispatcher.cpp \
>    services/service_node.cpp services/factorial_service.cpp \
>    services/fibonacci_service.cpp services/prime_service.cpp \
>    storage/logger.cpp scripts/test_day3_pipeline.cpp \
>    -o test_day3 && ./test_day3

test_day5:
>$(CXX) $(CXXFLAGS) \
>    common/utils.cpp common/serializer.cpp common/command.cpp \
>    graph/graph_manager.cpp auth/permission_manager.cpp registry/service_registry.cpp \
>    scheduler/scheduler.cpp ipc/pipe_channel.cpp dispatcher/dispatcher.cpp \
>    services/service_node.cpp services/factorial_service.cpp \
>    services/fibonacci_service.cpp services/prime_service.cpp \
>    storage/logger.cpp scripts/test_day5_graph_control.cpp \
>    -o test_day5 && ./test_day5

test_day5_perm:
>$(CXX) $(CXXFLAGS) \
>    common/utils.cpp common/serializer.cpp common/command.cpp \
>    graph/graph_manager.cpp auth/permission_manager.cpp registry/service_registry.cpp \
>    scheduler/scheduler.cpp ipc/pipe_channel.cpp dispatcher/dispatcher.cpp \
>    services/service_node.cpp services/factorial_service.cpp \
>    services/fibonacci_service.cpp services/prime_service.cpp \
>    storage/logger.cpp scripts/test_day5_permission_control.cpp \
>    -o test_day5_perm && ./test_day5_perm

.PHONY: all clean run run_user test_ipc test_day3 test_day5 test_day5_perm
