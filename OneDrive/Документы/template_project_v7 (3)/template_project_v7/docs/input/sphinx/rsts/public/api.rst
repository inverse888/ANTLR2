API
===

Контракты use case (входные порты)
----------------------------------

.. doxygenclass:: application::interfaces::ICreatePersonDataUseCase
.. doxygenstruct:: application::interfaces::CreatePersonDataParams
.. doxygenstruct:: application::interfaces::CreatePersonDataOptions
.. doxygenstruct:: application::interfaces::CreatePersonDataResult
.. doxygenclass:: application::interfaces::IReadPersonDataUseCase
.. doxygenclass:: application::interfaces::IUpdatePersonDataUseCase
.. doxygenclass:: application::interfaces::IDeletePersonDataUseCase

Порт хранилища (выходной порт)
------------------------------

.. doxygenclass:: application::ports::IPersonStoragePort

Адаптер JSON
------------

.. doxygenclass:: adapters::storage::IOFileAdapter
