// pybind11 bindings for PEU Adapter
// Provides Python access to the PEU adapter for authentication and Green Light

#include <pybind11/pybind11.h>
#include <pybind11/stl.h>
#include <pybind11/chrono.h>
#include <pybind11/functional.h>

#include "peu/peu_adapter.hpp"

namespace py = pybind11;
using namespace peu;

// Helper to convert PEUAdapterType to string
static std::string peu_adapter_type_to_string(PEUAdapterType type) {
    switch (type) {
        case PEUAdapterType::STUB: return "STUB";
        case PEUAdapterType::REAL: return "REAL";
        default: return "UNKNOWN";
    }
}

PYBIND11_MODULE(peu_adapter_python, m) {
    m.doc() = "PEU Adapter - Protected Execution Unit security adapter";

    // PEUAdapterType enum
    py::enum_<PEUAdapterType>(m, "PEUAdapterType")
        .value("STUB", PEUAdapterType::STUB)
        .value("REAL", PEUAdapterType::REAL)
        .export_values();

    // PEUAdapter interface
    py::class_<PEUAdapter, std::shared_ptr<PEUAdapter>>(m, "PEUAdapter")
        .def("authenticate_operator", &PEUAdapter::authenticate_operator)
        .def("validate_undisputed_token", &PEUAdapter::validate_undisputed_token)
        .def("validate_flex_token", &PEUAdapter::validate_flex_token)
        .def("request_green_light", &PEUAdapter::request_green_light)
        .def("check_fuel_level", &PEUAdapter::check_fuel_level)
        .def("consume_fuel", &PEUAdapter::consume_fuel)
        .def("get_fuel_level", &PEUAdapter::get_fuel_level)
        .def("report_incident", &PEUAdapter::report_incident)
        .def("request_warrant", &PEUAdapter::request_warrant)
        .def("verify_warrant", &PEUAdapter::verify_warrant)
        .def("trigger_buzzkill", &PEUAdapter::trigger_buzzkill)
        .def("check_buzzkill_status", &PEUAdapter::check_buzzkill_status)
        .def("send_to_room", &PEUAdapter::send_to_room)
        .def("broadcast_alarm", &PEUAdapter::broadcast_alarm)
        .def("get_sector_status", &PEUAdapter::get_sector_status)
        .def("is_sector_healthy", &PEUAdapter::is_sector_healthy)
        .def("initiate_scramble_boot", &PEUAdapter::initiate_scramble_boot)
        .def("verify_boot_integrity", &PEUAdapter::verify_boot_integrity)
        .def("shutdown", &PEUAdapter::shutdown);

    // Factory functions
    m.def("create_peu_adapter", [](PEUAdapterType type) {
        auto unique = create_peu_adapter();
        return std::shared_ptr<PEUAdapter>(unique.release());
    }, py::arg("type") = PEUAdapterType::STUB,
        "Create a PEU adapter. Default is STUB for testing.");

    m.def("create_peu_adapter_stub", []() {
        auto unique = create_peu_adapter_stub();
        return std::shared_ptr<PEUAdapter>(unique.release());
    }, "Create a STUB PEU adapter for testing.");

    // Utility functions
    m.def("peu_adapter_type_to_string", &peu_adapter_type_to_string);
}