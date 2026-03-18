#pragma once
#include "system_types.hpp"
#include <optional>

class CANBus {
public:
    void send(const CANMessage& msg);
    std::optional<CANMessage> receive();

    // For the demo, we let IO sim "inject" a message into the bus
    void injectRx(const CANMessage& msg);

private:
    std::optional<CANMessage> rx_;
};