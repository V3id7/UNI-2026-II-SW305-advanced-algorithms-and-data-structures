#include <iostream>
#include <array>
#include <format>
#include <span>//added by me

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

template <std::totally_ordered T, std::size_t N>
static constexpr void bubbleSort(std::array<T, N>& arr) noexcept
{
    int counter = 1;
    for (std::size_t i{0}; i < N; ++i)
    {
        bool swapped{false};
        // for (std::size_t j{0}; j < N - 1; ++j)
        for (std::size_t j{0}; j < N - 1 - i; ++j)
        {
            std::cout << std::format("{:2d} | i={:d} | j={:d} | ", counter++, i, j)
                      << printArray(arr) << "| ";
            if (arr[j] > arr[j + 1])
            {
                std::swap(arr[j], arr[j + 1]);
                std::cout << printArray(arr);
                swapped = true; // si nunca entra aquí, entonces, todos los elementos están ordenados
            }
            // counter++;
            std::cout << std::endl;
        }
        if (!swapped) break;
        std::cout << "----------------" << std::endl;
    }
}

static void sorting_algorithms_example_1()
{
    std::cout << "Bubble sort!" << std::endl;
    std::array<int, 8> a{1, 3, 8, 2, 9, 2, 5, 6};
    // std::cout << printArray(a) << std::endl;
    bubbleSort(a);
}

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

template <std::totally_ordered T>
static constexpr void ownMerge(std::span<T> arr, std::span<T> aux,
                               std::size_t a, std::size_t m,
                               std::size_t b) noexcept
{
    std::size_t i{a}; // [a, m>
    std::size_t j{m}; // [m, b>
    std::size_t k{a}; // índice para el array auxiliar
    while (i < m && j < b)
    {
        std::cout << std::format("i={:d}<{:d} | j={:d}<{:d} | k={:d}", i, m, j, b, k)
                  << std::endl;
        if (arr[i] <= arr[j])
        {
            aux[k++] = std::move(arr[i++]);
            // i++;
        }
        else
        {
            aux[k++] = std::move(arr[j++]);
            // j++;
        }
        // k++;
        std::cout << printSpan(arr) << "| " << printSpan(aux) << std::endl;
    }
    while (i < m)
    {
        aux[k++] = std::move(arr[i++]);
        // i++; k++;
        std::cout << printSpan(arr) << "| " << printSpan(aux) << std::endl;
    }
    while (j < b)
    {
        aux[k++] = std::move(arr[j++]);
        // j++; k++;
        std::cout << printSpan(arr) << "| " << printSpan(aux) << std::endl;
    }
    // volcado al array original
    for (std::size_t idx{a}; idx < b; ++idx)
    {
        arr[idx] = std::move(aux[idx]);
    }
}

template <std::totally_ordered T>
static constexpr void mergeSortRecursive(std::span<T> arr, std::span<T> aux,
                                         std::size_t a, std::size_t b) noexcept
{
    // caso base, sub array de tamaño 0 o 1 ya está ordenado
    if (b - a <= 1)
    {
        std::cout << std::format("subarray size 1: a={:d} | b={:d}", a, b)
                  << std::endl;
        return;
    }
    // punto medio
    const std::size_t m = a + (b - a) / 2;
    std::cout << std::format("a={:d} | m={:d} | b={:d}", a, m, b) << std::endl;
    mergeSortRecursive(arr, aux, a, m);
    mergeSortRecursive(arr, aux, m, b);
    ownMerge(arr, aux, a, m, b);
}

template <std::totally_ordered T, std::size_t N>
static constexpr void mergeSort(std::array<T, N>& arr) noexcept
{
    if constexpr (N <= 1)
    {
        return;
    }
    std::array<T, N> aux{};
    mergeSortRecursive(std::span<int>{arr}, std::span<int>{aux}, 0, N);
}

static void sorting_algorithms_example_2()
{
    std::cout << "Merge sort!" << std::endl;
    /*
    std::array<int, 8> arr{1, 2, 3, 6, 2, 5, 8, 9};
    std::array<int, 8> aux{};
    // std::cout << printArray(arr) << std::endl;
    // std::cout << printArray(aux) << std::endl;
    ownMerge(std::span<int>{arr}, std::span<int>{aux}, 0, 4, 8);
    std::cout << printArray(arr) << std::endl;
    */
    std::array<int, 8> a{1, 3, 8, 2, 9, 2, 5, 6};
    mergeSort(a);
}

int main()
{
    std::cout << "Sorting algorithms!" << std::endl;
    sorting_algorithms_example_1();
    sorting_algorithms_example_2();
    return 0;
}