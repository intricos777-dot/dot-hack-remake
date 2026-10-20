// Watermark: Living_Sin (intricos777-dot) + AI agents (Hermes, Lia, opencode) - collaborative work
#pragma once
#include <string>
#include <unordered_map>
namespace dot {
class Customization {
public:
  bool applySkin(const std::string& assetId);
  bool applyWeaponSkin(const std::string& assetId);
  bool applyAccessory(const std::string& slot, const std::string& assetId);
  std::unordered_map<std::string,std::string> currentLoadout() const;
};
}
