#include "ui_engine.hpp"

#include <stdexcept>

namespace demo {

void FileManager::mount_virtual_file(const std::string& path, const std::string& content) {
  files_[path] = content;
}

std::string FileManager::read_text(const std::string& path) const {
  const auto it = files_.find(path);
  if (it == files_.end()) {
    throw std::runtime_error("File not found: " + path);
  }
  return it->second;
}

UIElement::UIElement(std::string id) : id_(std::move(id)) {}

const std::string& UIElement::id() const { return id_; }

void UIElement::set_text(const std::string& text) { text_ = text; }

const std::string& UIElement::text() const { return text_; }

void UIElement::set_on_tap_native(std::function<void(const std::string&)> cb) {
  native_on_tap_ = std::move(cb);
}

#ifdef __EMSCRIPTEN__
void UIElement::bind_js_object(emscripten::val js_object) { js_object_ = std::move(js_object); }
#endif

void UIElement::dispatch_tap() {
#ifdef __EMSCRIPTEN__
  if (!js_object_.isUndefined() && js_object_.hasOwnProperty("on_tap")) {
    js_object_.call<void>("on_tap", id_, text_);
    return;
  }
#endif

  if (native_on_tap_) {
    native_on_tap_(id_);
  }
}

UINode::UINode(std::string id) : id_(std::move(id)), element_(std::make_shared<UIElement>(id_ + ":button")) {}

std::shared_ptr<UIElement> UINode::get_element() { return element_; }

bool UINode::load_ui_from_file(const FileManager& file_manager, const std::string& path) {
  const std::string content = file_manager.read_text(path);
  element_->set_text(content);
  return true;
}

void UINode::trigger_tap_from_engine() { element_->dispatch_tap(); }

}  // namespace demo
