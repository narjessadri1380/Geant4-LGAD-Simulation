cmake_minimum_required(VERSION 3.16)
project(LGAD_Sim)

# پیدا کردن Geant4
find_package(Geant4 REQUIRED ui_all vis_all)
include(${Geant4_USE_FILE})

# پیدا کردن ROOT
find_package(ROOT REQUIRED)
include_directories(${ROOT_INCLUDE_DIRS})

# معرفی پوشه include برای پیدا کردن فایل‌های هدر (.hh)
include_directories(include)

# آدرس‌دهی جدید برای پیدا کردن فایل‌ها در پوشه‌های src و include
file(GLOB sources "src/*.cc")
file(GLOB headers "include/*.hh")

# ساخت فایل اجرایی
add_executable(simulation ${sources} ${headers})

# اتصال کتابخانه‌های Geant4 و ROOT
target_link_libraries(simulation ${Geant4_LIBRARIES} ${ROOT_LIBRARIES})

add_custom_target(LGAD DEPENDS simulation)
