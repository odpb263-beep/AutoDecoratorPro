# AutoDecoratorPro — исходный проект

Это стартовый проект настоящего Geode-мода, а не готовый `.geode`-бинарник.
В текущей версии v0.1.0 проверяется загрузка мода в редакторе и добавлены
настройки выбора одного из 32 пресетов и интенсивности. Автоматическое
добавление декора к выделенным объектам ещё НЕ реализовано: для этого нужно
проверить API выделения и undo/redo на конкретной версии Geometry Dash.

## Сборка Windows

1. Установи Geometry Dash и Geode.
2. Установи Geode CLI, CMake, Git, LLVM/Clang, Ninja и Visual Studio Build Tools.
3. В терминале проекта выполни:
   ```sh
   geode sdk install
   geode sdk install-binaries
   geode build
   ```
4. Готовый `.geode` появится в папке сборки (если конфигурация SDK успешна).

## Сборка Android

Нужен компьютер с Android NDK. В Windows также нужен Ninja.
Установи Android NDK и задай `ANDROID_NDK_ROOT`, затем:
```sh
geode sdk install-binaries -p android64
geode build -p android64
```
Для 32-битной системы используй `android32`.
Скопируй собранный файл в:
`/storage/emulated/0/Android/media/com.geode.launcher/game/geode/mods/`

## Важно

Один универсальный `.geode` возможен только после корректной сборки/объединения
бинарников для нужных платформ. Сам исходный проект не устанавливается в игру.
Сделай резервную копию уровня перед тестированием любых будущих функций декора.
