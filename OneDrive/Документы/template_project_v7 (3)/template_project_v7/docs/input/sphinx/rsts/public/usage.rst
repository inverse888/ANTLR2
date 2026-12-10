Сборка и запуск
===============

Сборка и тесты::

    cmake -S . -B build
    cmake --build build
    ctest --test-dir build --output-on-failure

Справка по целям проекта::

    cmake --build build --target help_project

Документация (нужны Doxygen, Sphinx, breathe и sphinxcontrib-moderncmakedomain)::

    cmake -S . -B build -DBUILD_DOCS=ON
    cmake --build build --target docs

Документация подпроекта (его папка и ``subs/common``), например ``sender``::

    cmake --build build --target docs_sender

Результат: ``build/docs/subs/sender/sphinx/index.html``. Цель ``docs`` собирает
документацию всего проекта, цели ``docs_<подпроект>`` в общую сборку не входят.

Пакеты::

    cmake --build build --target package
    cmake --build build --target package_source

Работа с окном
--------------

* **Сохранить** — создаёт запись в выбранном ``*.json`` (Create).
* **Загрузить** — читает запись и заполняет поля (Read).
* **Изменить** — перезаписывает существующую запись (Update).
* **Удалить** — удаляет файл записи и очищает поля (Delete).

По умолчанию файл лежит в ``%APPDATA%/QtProject/<подпроект>/person.json``
(в Linux — ``~/.local/share/QtProject/<подпроект>/person.json``).
