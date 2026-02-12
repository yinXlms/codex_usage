#include <emscripten/bind.h>
#include <emscripten/val.h>

#include "ui_engine.hpp"

using namespace emscripten;

EMSCRIPTEN_BINDINGS(game_engine_demo) {
  class_<demo::FileManager>("file_manager")
      .constructor<>()
      .function("mount_virtual_file", &demo::FileManager::mount_virtual_file)
      .function("read_text", &demo::FileManager::read_text);

  class_<demo::UIElement>("ui_element")
      .smart_ptr<std::shared_ptr<demo::UIElement>>("ui_element_ptr")
      .function("id", &demo::UIElement::id)
      .function("text", &demo::UIElement::text)
      .function("bind_js_object", &demo::UIElement::bind_js_object)
      .function("dispatch_tap", &demo::UIElement::dispatch_tap);

  class_<demo::UINode>("ui_node")
      .constructor<std::string>()
      .function("get_element", &demo::UINode::get_element)
      .function("load_ui_from_file", &demo::UINode::load_ui_from_file)
      .function("trigger_tap_from_engine", &demo::UINode::trigger_tap_from_engine);
}
