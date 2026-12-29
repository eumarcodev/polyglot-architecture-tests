cmake_minimum_required(VERSION 3.28)
project(shop LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
add_compile_options(-Wall -Wextra -Wpedantic -Werror)
include_directories(src)

add_library(shared INTERFACE)
add_library(legacy STATIC src/legacy/price_calculator.cpp)

add_library(orders_domain INTERFACE)
add_library(orders_application STATIC src/features/orders/application/place_order.cpp)
target_link_libraries(orders_application PUBLIC orders_domain shared)
add_library(orders_infrastructure STATIC src/features/orders/infrastructure/legacy_pricing_adapter.cpp)
target_link_libraries(orders_infrastructure PUBLIC orders_application PRIVATE legacy)

add_library(billing_domain INTERFACE)
add_library(billing_application STATIC src/features/billing/application/issue_invoice.cpp)
target_link_libraries(billing_application PUBLIC billing_domain shared)
add_library(billing_infrastructure INTERFACE)
target_link_libraries(billing_infrastructure INTERFACE billing_application)

enable_testing()

add_executable(behaviour_test tests/behaviour_test.cpp)
target_link_libraries(behaviour_test PRIVATE orders_infrastructure billing_infrastructure)
add_test(NAME behaviour COMMAND behaviour_test)

add_executable(architecture_test tests/architecture_test.cpp)
add_test(NAME architecture COMMAND architecture_test ${CMAKE_CURRENT_SOURCE_DIR}/src)
