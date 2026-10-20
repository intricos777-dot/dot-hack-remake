// Watermark: Living_Sin (intricos777-dot) + AI agents (Hermes, Lia, opencode) - collaborative work
#pragma once
#include "Common.hpp"
namespace dot {
class Physics {
public:
  bool init(const AppConfig& cfg);
  void step(float dt);
  void shutdown();
};
}
