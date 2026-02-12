# C++ + Emscripten 游戏引擎示例

这个示例实现了你要求的流程：

- C++ 提供 `ui_node` / `ui_element` / `file_manager`。
- `ui_node.get_element()` 返回 `std::shared_ptr<ui_element>`。
- 通过 Emscripten Embind 将这些类和函数绑定到 JS。
- JS demo 里调用 `get_element()` 拿到 `ui_element`，并在 C++ 侧触发回调该 JS 对象的 `on_tap`。

## 目录

- `src/ui_engine.hpp` / `src/ui_engine.cpp`: 核心引擎逻辑。
- `src/bindings.cpp`: Emscripten Embind 绑定。
- `demo/game_demo.js`: JS 游戏 demo。
- `test/native_smoke_test.cpp`: 本地 C++ 自测（不依赖 emcc）。

## 构建 Emscripten 版本

```bash
emcc src/ui_engine.cpp src/bindings.cpp \
  -std=c++17 \
  -sMODULARIZE=1 \
  -sEXPORT_ES6=0 \
  -sENVIRONMENT=node \
  -o demo/engine.js
```

## 运行 JS Demo

```bash
node demo/game_demo.js
```

预期输出包含：

- `[JS] loaded ui text: 开始游戏按钮`
- `[JS] on_tap called. ...`

## 本地自测（无需 emcc）

```bash
g++ -std=c++17 src/ui_engine.cpp test/native_smoke_test.cpp -o /tmp/native_smoke_test
/tmp/native_smoke_test
```
