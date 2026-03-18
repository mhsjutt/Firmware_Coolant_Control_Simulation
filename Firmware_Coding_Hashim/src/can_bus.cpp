#include "can_bus.hpp"
#include <iostream>

void CANBus::send(const CANMessage& msg) {
    std::cout << "[CAN TX] ID=0x" << std::hex << msg.id << std::dec
              << " data=" << msg.data << "\n";
}

std::optional<CANMessage> CANBus::receive() {
    auto out = rx_;
    rx_.reset();
    return out;
}

void CANBus::injectRx(const CANMessage& msg) {
    rx_ = msg;
}