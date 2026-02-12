#pragma once

#include <functional>
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

#ifdef __EMSCRIPTEN__
#include <emscripten/val.h>
#endif

namespace demo {

class FileManager {
 public:
  void mount_virtual_file(const std::string& path, const std::string& content);
  std::string read_text(const std::string& path) const;

 private:
  std::unordered_map<std::string, std::string> files_;
};

class UIElement {
 public:
  explicit UIElement(std::string id);

  const std::string& id() const;

  void set_text(const std::string& text);
  const std::string& text() const;

  void set_on_tap_native(std::function<void(const std::string&)> cb);

#ifdef __EMSCRIPTEN__
  void bind_js_object(emscripten::val js_object);
#endif

  void dispatch_tap();

 private:
  std::string id_;
  std::string text_;
  std::function<void(const std::string&)> native_on_tap_;

#ifdef __EMSCRIPTEN__
  emscripten::val js_object_ = emscripten::val::undefined();
#endif
};

class UINode {
 public:
  explicit UINode(std::string id);

  std::shared_ptr<UIElement> get_element();
  bool load_ui_from_file(const FileManager& file_manager, const std::string& path);
  void trigger_tap_from_engine();

 private:
  std::string id_;
  std::shared_ptr<UIElement> element_;
};

}  // namespace demo
