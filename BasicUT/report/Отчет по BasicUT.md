Выполнил Семенюк И. В.
ИТНиЦФ 1ИВТ2
## Вывод консольного приложения и тестового раннера (успешное прохождение)

Запуск основного приложения `BasicUT.exe` для нескольких входных значений (включая новый тип конвертации `MeterToKilometer`) и запуск тестового раннера `BasicUTRunner.exe`:

![Вывод BasicUT и BasicUTRunner](images/app_and_tests.png)

Запуск тестирования через утилиту `ctest -C Debug --output-on-failure`:

![Вывод ctest](images/ctest_pass.png)
## Пример провала теста при внесении ошибки в код

Для проверки информативности доработанного класса `CFixture` в функцию `NConverter::Convert` для случая `MeterToKilometer` была временно внесена ошибка (`return in / 100;` вместо `return in / 1000;`). При запуске `BasicUTRunner.exe` раннер корректно определил провал и вывел имя упавшего теста:

![Провал теста TestMeterToKilometer](images/test_fail.png)

## Вариант 1. Конвертер массы (`MassConverter`)
 
![Вывод BasicUT с режимом mass](images/app_mass.png)

![Вывод BasicUTRunner для 14 тестов](images/tests_mass.png)