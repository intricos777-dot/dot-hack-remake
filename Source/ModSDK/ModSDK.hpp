// Watermark: Living_Sin (intricos777-dot) + AI agents (Hermes, Lia, opencode) - collaborative work
#pragma once
#include <string>
#include <unordered_map>
namespace dot {
struct ModManifest { std::string id; std::string version; std::string entry; };
class ModSDK {
public:
  bool loadMod(const std::string& path);
  void unloadMod(const std::string& id);
  void callHook(const std::string& name, const std::unordered_map<std::string,std::string>& args);
};
}
