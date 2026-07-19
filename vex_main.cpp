#include <fstream>
#include <iostream>
#include <string>
#include <sycl/sycl.hpp>
#include <cmath>
#include <cstring>
#include <cstdio>

#include <array>
#include <cstddef>
#include <cstdint>
#include <exception>
#include <stdexcept>
#include <vector>

#include "sigmoid_lut.hpp"
#include "sin_lut.hpp"
#include "cos_lut.hpp"

using namespace sycl;
using namespace std;


/*
 * Canonical Vexel execution state.
 */
struct VexelUnit {
    // 32 bits total for the complex phase state
    uint16_t phase_w;  // Real component, quantized integer
    uint16_t phase_v;  // Combined vector component indicator

    // 32 bits total for the biological thrifty state
    uint32_t active_state  : 2;   // 0=Dormant ... 3=Active
    uint32_t threshold     : 8;   // Dynamic firing threshold
    uint32_t history_clock : 8;   // Hysteresis/refractory countdown
    uint32_t dirty_bit     : 1;   // Requires neighbor evaluation
    uint32_t padding       : 13;  // Reserved
};

static_assert(
    sizeof(VexelUnit) == 8,
    "VexelUnit must occupy exactly eight bytes."
);


struct DeviceLimits {
    size_t max_work_group_size;
    sycl::range<2> max_work_item_sizes;
    uint64_t local_mem_size;
    uint32_t max_compute_units;
    uint32_t max_num_sub_groups;
    vector<size_t> sub_group_sizes;
};


struct TileShape {
    size_t rows;
    size_t columns;
};


static DeviceLimits query_device_limits(const sycl::device& device)
{
    DeviceLimits limits{
        device.get_info<
            sycl::info::device::max_work_group_size>(),

        device.get_info<
            sycl::info::device::max_work_item_sizes<2>>(),

        device.get_info<
            sycl::info::device::local_mem_size>(),

        device.get_info<
            sycl::info::device::max_compute_units>(),

        device.get_info<
            sycl::info::device::max_num_sub_groups>(),

        device.get_info<
            sycl::info::device::sub_group_sizes>()
    };

    cout << "\nSelected SYCL device\n";
    cout << "--------------------\n";

    cout << "Name:                  "
         << device.get_info<sycl::info::device::name>()
         << '\n';

    cout << "Vendor:                "
         << device.get_info<sycl::info::device::vendor>()
         << '\n';

    cout << "Driver:                "
         << device.get_info<sycl::info::device::driver_version>()
         << '\n';

    cout << "Compute units:         "
         << limits.max_compute_units
         << '\n';

    cout << "Maximum group size:    "
         << limits.max_work_group_size
         << '\n';

    cout << "Maximum 2-D dimensions:"
         << ' '
         << limits.max_work_item_sizes[0]
         << " x "
         << limits.max_work_item_sizes[1]
         << '\n';

    cout << "Local memory:          "
         << limits.local_mem_size
         << " bytes\n";

    cout << "Maximum sub-groups:    "
         << limits.max_num_sub_groups
         << '\n';

    cout << "Sub-group sizes:       ";

    for (const size_t size : limits.sub_group_sizes) {
        cout << size << ' ';
    }

    cout << "\n\n";

    return limits;
}


static size_t tile_local_memory_required(
    const TileShape tile,
    const size_t halo_radius)
{
    const size_t stored_rows =
        tile.rows + (2 * halo_radius);

    const size_t stored_columns =
        tile.columns + (2 * halo_radius);

    return stored_rows *
           stored_columns *
           sizeof(VexelUnit);
}


static bool tile_is_legal(
    const TileShape tile,
    const DeviceLimits& limits,
    const size_t halo_radius)
{
    const size_t work_group_size =
        tile.rows * tile.columns;

    const size_t local_memory_required =
        tile_local_memory_required(tile, halo_radius);

    return
        tile.rows <= limits.max_work_item_sizes[0] &&

        tile.columns <= limits.max_work_item_sizes[1] &&

        work_group_size <= limits.max_work_group_size &&

        local_memory_required <= limits.local_mem_size;
}


static TileShape choose_tile(
    const DeviceLimits& limits,
    const size_t halo_radius)
{
    /*
     * Ordered by preference.
     *
     * 8 x 32:
     *     256 work-items, rows aligned to a common 32-lane
     *     execution width.
     *
     * 16 x 16:
     *     Same work-group size with square spatial geometry.
     *
     * Smaller alternatives permit execution on more limited
     * devices or leave additional resources available.
     */
    constexpr array<TileShape, 7> candidates{{
        { 8, 32 },
        {16, 16 },
        { 4, 32 },
        { 8, 16 },
        { 8,  8 },
        { 4,  8 },
        { 1,  1 }
    }};

    for (const TileShape candidate : candidates) {
        if (tile_is_legal(candidate, limits, halo_radius)) {
            return candidate;
        }
    }

    throw runtime_error(
        "No legal Vexel work-group geometry was found."
    );
}


int main(int argc, char* argv[])
{
    try {
        sycl::async_handler async_handler =
            [](sycl::exception_list exceptions) {
                for (const auto& exception : exceptions) {
                    try {
                        rethrow_exception(exception);
                    }
                    catch (const sycl::exception& error) {
                        cerr
                            << "Asynchronous SYCL error: "
                            << error.what()
                            << '\n';
                    }
                }
            };

        /*
         * Require an actual GPU.
         *
         * This intentionally fails rather than silently running the
         * Vexel engine on a CPU selected by the default selector.
         */
        sycl::queue q{
            sycl::gpu_selector_v,
            async_handler
        };

        const sycl::device device = q.get_device();

        const DeviceLimits limits =
            query_device_limits(device);

        constexpr size_t halo_radius = 1;

        const TileShape tile =
            choose_tile(limits, halo_radius);

        const size_t work_group_size =
            tile.rows * tile.columns;

        const size_t local_memory_required =
            tile_local_memory_required(
                tile,
                halo_radius
            );

        cout << "Selected Vexel geometry\n";
        cout << "-----------------------\n";

        cout << "Tile:                  "
             << tile.rows
             << " x "
             << tile.columns
             << '\n';

        cout << "Work-items per group:  "
             << work_group_size
             << '\n';

        cout << "Halo radius:           "
             << halo_radius
             << '\n';

        cout << "Local tile dimensions: "
             << tile.rows + (2 * halo_radius)
             << " x "
             << tile.columns + (2 * halo_radius)
             << '\n';

        cout << "Local memory required: "
             << local_memory_required
             << " bytes\n\n";


        /*
         * These become the local dimensions used by the kernel:
         *
         * sycl::range<2> local_range{
         *     tile.rows,
         *     tile.columns
         * };
         *
         * Existing program initialization continues here.
         */


        /*
         * Before exiting after asynchronous kernel work:
         *
         * q.wait_and_throw();
         */

        return 0;
    }
    catch (const sycl::exception& error) {
        cerr
            << "SYCL failure: "
            << error.what()
            << '\n';

        return 1;
    }
    catch (const exception& error) {
        cerr
            << "Failure: "
            << error.what()
            << '\n';

        return 1;
    }
}