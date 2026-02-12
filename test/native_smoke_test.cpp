#include <cassert>
#include <iostream>
#include <string>

#include "../src/ui_engine.hpp"

int main() {
  demo::FileManager file_manager;
  file_manager.mount_virtual_file("ui/panel.txt", "按钮-测试");

  demo::UINode node("main");
  const bool loaded = node.load_ui_from_file(file_manager, "ui/panel.txt");
  assert(loaded);

  auto element = node.get_element();
  assert(element->text() == "按钮-测试");

  std::string tapped;
  element->set_on_tap_native([&tapped](const std::string& id) { tapped = id; });
  node.trigger_tap_from_engine();

  assert(!tapped.empty());
  std::cout << "native smoke test passed: tapped=" << tapped << "\n";
  return 0;
}
