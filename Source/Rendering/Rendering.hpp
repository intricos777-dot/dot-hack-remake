// Watermark: Living_Sin (intricos777-dot) + AI agents (Hermes, Lia, opencode) - collaborative work
#pragma once
#include "Common.hpp"
namespace dot {
class Renderer {
public:
  bool init(const AppConfig& cfg);
  void beginFrame();
  void endFrame();
  void shutdown();
};
}
