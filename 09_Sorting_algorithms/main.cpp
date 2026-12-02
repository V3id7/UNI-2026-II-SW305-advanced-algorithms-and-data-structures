#include <iostream>
#include <array>
#include <format>
#include <span> // Added by me to use std::span.
#include <string>   // added by me (std::string, std::to_string)
#include <utility>  // added by me (std::swap, std::move)


// Build a string containing the array's values, separated by spaces.
template <typename T, std::size_t N>
static std::string printArray(std::array<T, N>& data)
{
    std::string str{};

    for (T datum : data)
    {
        str += std::to_string(datum);
        str += ' ';
    }

    return str;
}


// Compare adjacent elements and swap them when they are out of order.
// Each completed pass leaves the largest remaining value at the right end.
template <std::totally_ordered T, std::size_t N>
static constexpr void bubbleSort(std::array<T, N>& arr) noexcept
{
    int counter = 1;

    for (std::size_t i{0}; i < N; ++i)
    {
        std::cout << std::format("\n--- Bubble sort pass: i={} ---", i) << std::endl;
        std::cout << "Step | Pass | Pair index | Before comparison | After swap (if needed)" << std::endl;

        // Reset the flag so each pass records only its own swaps.
        bool swapped{false};

        // Earlier version: compare across the full range on every pass.
        // for (std::size_t j{0}; j < N - 1; ++j)

        // Skip the elements already placed at the right end by earlier passes.
        for (std::size_t j{0}; j < N - 1 - i; ++j)
        {
            std::cout << std::format("{:2d} | i={:d} | j={:d} | ", counter++, i, j)
                      << printArray(arr) << "| ";

            if (arr[j] > arr[j + 1])
            {
                std::swap(arr[j], arr[j + 1]);
                std::cout << printArray(arr);

                // If no pair requires a swap during this pass, the array is sorted.
                swapped = true;
            }

            // counter++;
            std::cout << std::endl;
        }

        std::cout << std::format("Pass complete. A swap occurred: {}", swapped) << std::endl;

        // Stop when a complete pass makes no swaps.
        if (!swapped) break;

        std::cout << "----------------" << std::endl;
    }
}


// Demonstrate bubble sort with repeated and unordered values.
static void sorting_algorithms_example_1()
{
    std::cout << "\n========== Sorting example 1: bubble sort ==========" << std::endl;

    std::cout << "Bubble sort!" << std::endl;

    std::array<int, 8> a{1, 3, 8, 2, 9, 2, 5, 6};

    // std::cout << printArray(a) << std::endl;

    std::cout << "\nInitial array: " << printArray(a) << std::endl;
    std::cout << "\n--- Starting adjacent comparisons ---" << std::endl;

    bubbleSort(a);

    std::cout << "\n--- Bubble sort complete ---" << std::endl;
    std::cout << "Sorted array: " << printArray(a) << std::endl;
}


// Build a string containing all values visible through the span.
template <typename T>
static std::string printSpan(std::span<T>& data)
{
    std::string str{};

    for (T datum : data)
    {
        str += std::to_string(datum);
        str += ' ';
    }

    return str;
}


// Merge two already sorted ranges: [a, m) and [m, b).
// Write the merged values into aux[a, b), then transfer them back to arr[a, b).
template <std::totally_ordered T>
static constexpr void ownMerge(std::span<T> arr, std::span<T> aux,
                               std::size_t a, std::size_t m,
                               std::size_t b) noexcept
{
    std::cout << std::format(
            "\n--- Merging ranges [{}, {}) and [{}, {}) ---", a, m, m, b)
              << std::endl;

    std::cout << "Array before merging: " << printSpan(arr) << std::endl;
    std::cout << "Trace columns: full array | full auxiliary array" << std::endl;
    std::cout << std::format(
            "Only auxiliary positions [{}, {}) are being filled in this merge.", a, b)
              << std::endl;

    std::size_t i{a}; // Read position in the left range [a, m).
    std::size_t j{m}; // Read position in the right range [m, b).
    std::size_t k{a}; // Write position in the auxiliary array.


    // Compare the next available value from each range.
    std::cout << "\nComparing values while both ranges have elements:" << std::endl;

    while (i < m && j < b)
    {
        std::cout << std::format("i={:d}<{:d} | j={:d}<{:d} | k={:d}", i, m, j, b, k)
                  << std::endl;

        if (arr[i] <= arr[j])
        {
            std::cout << std::format(
                    "Take the left value: arr[{}] -> aux[{}]", i, k)
                      << std::endl;

            aux[k++] = std::move(arr[i++]);

            // i++;
        }
        else
        {
            std::cout << std::format(
                    "Take the right value: arr[{}] -> aux[{}]", j, k)
                      << std::endl;

            aux[k++] = std::move(arr[j++]);

            // j++;
        }

        // k++;
        std::cout << printSpan(arr) << "| " << printSpan(aux) << std::endl;
    }


    // Transfer any values still remaining in the left range.
    std::cout << "\nChecking for remaining values in the left range:" << std::endl;

    while (i < m)
    {
        std::cout << std::format(
                "Take the remaining left value: arr[{}] -> aux[{}]", i, k)
                  << std::endl;

        aux[k++] = std::move(arr[i++]);

        // i++; k++;
        std::cout << printSpan(arr) << "| " << printSpan(aux) << std::endl;
    }


    // Transfer any values still remaining in the right range.
    std::cout << "\nChecking for remaining values in the right range:" << std::endl;

    while (j < b)
    {
        std::cout << std::format(
                "Take the remaining right value: arr[{}] -> aux[{}]", j, k)
                  << std::endl;

        aux[k++] = std::move(arr[j++]);

        // j++; k++;
        std::cout << printSpan(arr) << "| " << printSpan(aux) << std::endl;
    }


    // Transfer the completed auxiliary range back into the original array.
    std::cout << std::format(
            "\nTransferring aux[{}, {}) back into arr[{}, {}):", a, b, a, b)
              << std::endl;

    for (std::size_t idx{a}; idx < b; ++idx)
    {
        arr[idx] = std::move(aux[idx]);
    }

    std::cout << "Array after merging: " << printSpan(arr) << std::endl;
    std::cout << std::format("--- Merge complete for range [{}, {}) ---", a, b)
              << std::endl;
}


// Sort the range [a, b) by recursively sorting its halves and merging them.
// b is the excluded end position, not the index of the last element.
template <std::totally_ordered T>
static constexpr void mergeSortRecursive(std::span<T> arr, std::span<T> aux,
                                         std::size_t a, std::size_t b) noexcept
{
    std::cout << std::format("\n>>> Enter recursive call: range [{}, {})", a, b)
              << std::endl;

    // Base case: a range containing zero or one element is already sorted.
    if (b - a <= 1)
    {
        std::cout << std::format("Base case: subarray size 0 or 1: a={:d} | b={:d}", a, b)
                  << std::endl;

        std::cout << "Return to the caller without splitting this range." << std::endl;

        return;
    }


    // Find the midpoint to divide the current range into two halves.
    const std::size_t m = a + (b - a) / 2;

    std::cout << std::format("a={:d} | m={:d} | b={:d}", a, m, b) << std::endl;


    // Finish sorting the left half before starting the right half.
    std::cout << std::format("Next: sort the left range [{}, {}).", a, m)
              << std::endl;

    mergeSortRecursive(arr, aux, a, m);


    std::cout << std::format(
            "\nLeft range [{}, {}) is ready. Next: sort the right range [{}, {}).",
            a, m, m, b)
              << std::endl;

    mergeSortRecursive(arr, aux, m, b);


    // Both halves are now sorted and ready to merge.
    std::cout << std::format(
            "\nBoth halves are ready. Next: merge them into range [{}, {}).", a, b)
              << std::endl;

    ownMerge(arr, aux, a, m, b);

    std::cout << std::format("<<< Return from sorted range [{}, {})", a, b)
              << std::endl;
}


// Allocate one auxiliary array and start sorting the full range.
template <std::totally_ordered T, std::size_t N>
static constexpr void mergeSort(std::array<T, N>& arr) noexcept
{
    // Arrays containing zero or one element need no sorting.
    if constexpr (N <= 1)
    {
        std::cout << "\nThe array has at most one element; no sorting is needed." << std::endl;

        return;
    }


    std::cout << "\n--- Creating the auxiliary array ---" << std::endl;

    std::array<T, N> aux{};

    std::cout << "Initial auxiliary array: " << printArray(aux) << std::endl;
    std::cout << std::format("\n--- Starting recursion over range [0, {}) ---", N)
              << std::endl;

    mergeSortRecursive(std::span<int>{arr}, std::span<int>{aux}, 0, N);
}


// Demonstrate merge sort, with a disabled example of merging two sorted halves.
static void sorting_algorithms_example_2()
{
    std::cout << "\n========== Sorting example 2: merge sort ==========" << std::endl;

    std::cout << "Merge sort!" << std::endl;


    // Disabled example: merge two adjacent halves that are already sorted.
    /*
    std::array<int, 8> arr{1, 2, 3, 6, 2, 5, 8, 9};
    std::array<int, 8> aux{};
    // std::cout << printArray(arr) << std::endl;
    // std::cout << printArray(aux) << std::endl;
    ownMerge(std::span<int>{arr}, std::span<int>{aux}, 0, 4, 8);
    std::cout << printArray(arr) << std::endl;
    */


    std::array<int, 8> a{1, 3, 8, 2, 9, 2, 5, 6};

    std::cout << "\nInitial array: " << printArray(a) << std::endl;

    mergeSort(a);

    std::cout << "\n--- Merge sort complete ---" << std::endl;
    std::cout << "Sorted array: " << printArray(a) << std::endl;
}


int main()
{
    std::cout << "Sorting algorithms!" << std::endl;

    sorting_algorithms_example_1();

    sorting_algorithms_example_2();

    return 0;
}