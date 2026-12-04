#pragma once
#include "core/Workspace.h"
#include <filesystem>
namespace wwm {
bool load_state(const std::filesystem::path&, State&, std::string& error);
bool save_state(const std::filesystem::path&, const State&, std::string& error);
}
