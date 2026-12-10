Архитектура
===========

Слои и правило зависимостей
---------------------------

.. code-block:: text

    domain          бизнес-правила (Person), только std
      ^
    application     use case, DTO, interfaces (входные порты), ports (выходные), только std
      ^
    adapters        driving: PersonController (Qt-сигналы -> use case)
                    driven:  IOFileAdapter (порт хранилища -> QJsonDocument + QFile)
      ^
    presentation    BaseWindow (окно), BaseCoordinator (окно <-> контроллер)
      ^
    infrastructure  bootstrap (BaseBootstrap: запуск; app/main.cpp — точка входа каждого приложения), composition (BaseComposition: сборка объектов)
    shared          QtLib (Qt::Widgets + Qt::Core) и QtLibTest (QtLib + Qt::Test):
                    CMake-библиотеки доступа к Qt для остальных слоёв

Внутренние слои ничего не знают о внешних. Qt подключается только во внешних
слоях; ``domain`` и ``application`` от Qt не зависят, а AUTOMOC/AUTOUIC
включены только у целей с ``Q_OBJECT`` или ``.ui``.

Поток кнопки
------------

``BaseWindow`` (сигнал) → ``BaseCoordinator`` → ``PersonController``
→ ``I*PersonDataUseCase`` → ``IPersonStoragePort`` → ``IOFileAdapter`` → ``*.json``

* **что** записывать — поля ``Params`` (ФИО, почта);
* **куда** — ``destination`` / ``location`` в ``Params``;
* **как** — адаптер, выбранный в ``BaseComposition``.

Именование
----------

Use case называются по схеме ``<Action><Context><Type>``:
``CreatePersonDataUseCase``, ``ReadPersonDataUseCase``,
``UpdatePersonDataUseCase``, ``DeletePersonDataUseCase``.
У каждого есть ``Params``, ``Result`` и при необходимости ``Options``.

Подключение каталогов
---------------------

В каждой папке ``subs`` лежит свой ``CMakeLists.txt``; промежуточные содержат
одну строку ``scan_current_dir()``, которая подключает следующий уровень.
