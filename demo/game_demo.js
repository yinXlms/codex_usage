/*
 * 运行方式：
 * 1) 先用 emcc 生成 demo/engine.js 和 demo/engine.wasm
 * 2) node demo/game_demo.js
 */

const createModule = require('./engine.js');

async function runDemo() {
  const Module = await createModule();

  const fileManager = new Module.file_manager();
  const node = new Module.ui_node('root_ui');

  fileManager.mount_virtual_file('ui/main_panel.txt', '开始游戏按钮');
  node.load_ui_from_file(fileManager, 'ui/main_panel.txt');

  const element = node.get_element();

  // JS 层得到 C++ ui_element 代理对象，并定义 on_tap。
  element.on_tap = function on_tap(id, text) {
    console.log(`[JS] on_tap called. id=${id}, text=${text}`);
  };

  // 把 JS 代理对象回传给 C++，供引擎回调。
  element.bind_js_object(element);

  console.log(`[JS] loaded ui text: ${element.text()}`);
  node.trigger_tap_from_engine();

  // 清理 embind 对象。
  element.delete();
  node.delete();
  fileManager.delete();
}

runDemo().catch((err) => {
  console.error(err);
  process.exitCode = 1;
});
