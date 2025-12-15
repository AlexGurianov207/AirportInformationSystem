cmake_minimum_required(VERSION 3.16)
project(AirportSystem)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Core Widgets)

qt_standard_project_setup()

# ��������� ����� ��� include ����������
include_directories(${CMAKE_SOURCE_DIR}/includes)

# ����������
set(EXCEPTION_SOURCES
    src/exceptions/AirportException.cpp
    src/exceptions/BookingException.cpp
    src/exceptions/FileLoadException.cpp
    src/exceptions/ValidationException.cpp
)

set(EXCEPTION_HEADERS
    includes/exceptions/AirportException.h
    includes/exceptions/BookingException.h
    includes/exceptions/FileLoadException.h
    includes/exceptions/ValidationException.h
)

# �������
set(SERVICE_SOURCES
    src/services/FlightService.cpp
    src/services/BookingService.cpp
    src/services/SearchService.cpp
    src/services/FileService.cpp
    src/services/PersistenceManager.cpp
)

set(SERVICE_HEADERS
    includes/services/FlightService.h
    includes/services/BookingService.h
    includes/services/SearchService.h
    includes/services/FileService.h
    includes/services/PersistenceManager.h
)

# ������
set(MODEL_SOURCES
    src/models/Flight.cpp
    src/models/Airplane.cpp
    src/models/AirplaneFactory.cpp
    src/models/Seat.cpp
    src/models/City.cpp
    src/models/CityManager.cpp
    src/models/AirportSystem.cpp
)

set(MODEL_HEADERS
    includes/models/Flight.h
    includes/models/Airplane.h
    includes/models/AirplaneFactory.h
    includes/models/Seat.h
    includes/models/City.h
    includes/models/CityManager.h
    includes/models/Transport.h
    includes/models/AirportSystem.h
)

# �������������
set(VIEW_SOURCES
    src/views/MainWindow.cpp
    src/views/FlightManagementView.cpp
    src/views/BookingView.cpp
    src/views/SearchView.cpp
    src/views/BoardView.cpp
)

set(VIEW_HEADERS
    includes/views/MainWindow.h
    includes/views/FlightManagementView.h
    includes/views/BookingView.h
    includes/views/SearchView.h
    includes/views/BoardView.h
)

# �������
set(DIALOG_SOURCES
    src/dialogs/AddFlightDialog.cpp
    src/dialogs/EditFlightDialog.cpp
    src/dialogs/FlightDetailsDialog.cpp
    src/dialogs/BaseFlightDialog.cpp
)

set(DIALOG_HEADERS
    includes/dialogs/AddFlightDialog.h
    includes/dialogs/EditFlightDialog.h
    includes/dialogs/FlightDetailsDialog.h
    includes/dialogs/BaseFlightDialog.h
)

# �������
set(UTIL_SOURCES
    src/utils/FlightValidator.cpp
)

set(UTIL_HEADERS
    includes/utils/ContainerUtils.h
    includes/utils/IteratorRange.h
    includes/utils/IteratorRangeUtils.h
    includes/utils/FlightValidator.h
)

# �������� �����
set(MAIN_SOURCES
    src/main.cpp
)

# UI файлы (раскомментируйте, если создадите UI файл)
# set(UI_FILES
#     ui/mainwindow.ui
# )

# ����������� ���� ����������
set(ALL_SOURCES
    ${MAIN_SOURCES}
    ${EXCEPTION_SOURCES}
    ${SERVICE_SOURCES}
    ${MODEL_SOURCES}
    ${VIEW_SOURCES}
    ${DIALOG_SOURCES}
    ${UTIL_SOURCES}
)

set(ALL_HEADERS
    ${MAIN_HEADERS}
    ${EXCEPTION_HEADERS}
    ${SERVICE_HEADERS}
    ${MODEL_HEADERS}
    ${VIEW_HEADERS}
    ${DIALOG_HEADERS}
    ${UTIL_HEADERS}
)

# �������� ������������ �����
qt6_add_executable(AirportSystem
    ${ALL_SOURCES}
    ${ALL_HEADERS}
    # ${UI_FILES}  # Раскомментируйте, если создадите UI файл
)

target_link_libraries(AirportSystem PRIVATE
    Qt6::Core
    Qt6::Widgets
)