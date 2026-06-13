#pragma once
#include "Response.hpp"
#include "ValidationFunctions.hpp"
#include <array>
#include <vector>
#include <iostream>
#include <string>
#include <iomanip>

namespace ConsoleIO
{
    /**
     * @brief Prompts the user to enter an integer value and validates the input.
     *
     * @param strPrompt The message displayed to the user before taking input.
     * @param pfnValidation Pointer to a validation function that checks whether the entered
     * integer satisfies validation rules. Can be nullptr if no validation is required.
     * @param strValidationErrorMessage Error message displayed when validation fails.
     * @return A valid integer entered by the user.
     */
    int GetInteger(const std::string &strPrompt, bool (*pfnValidation)(int) = nullptr, const std::string &strValidationErrorMessage = "");

    /**
     * @brief Reads a string from user input with optional validation.
     *
     * @param strData Buffer to store the input string.
     * @param nBufferSize Size of the buffer.
     * @param strPrompt Message displayed to the user before input.
     * @param pfnValidation Optional validation function for the input string.
     * @param strValidationErrorMessage Error message displayed when validation fails.
     */
    void GetString(char *strData, int nBufferSize, const std::string &strPrompt, bool (*pfnValidation)(char *) = nullptr,
                   const std::string &strValidationErrorMessage = "");

    std::string GetString(
        const std::string &strPrompt,
        bool (*pfnValidation)(const std::string &) = nullptr,
        const std::string &strValidationErrorMessage = "");

    /**
     * @brief Displays a message on the console.
     *
     * @param strMessage The message to be printed.
     */
    void PrintMessage(const std::string &strMessage, RESPONSE_STATUS enumResponseStatus);

    /**
     * @brief Prompts the user to enter an double value and validates the input.
     *
     * @param strPrompt The message displayed to the user before taking input.
     * @param pfnValidation Pointer to a validation function that checks whether the entered
     * double satisfies validation rules. Can be nullptr if no validation is required.
     * @param strValidationErrorMessage Error message displayed when validation fails.
     * @return A valid double entered by the user.
     */
    double GetDouble(const std::string &strPrompt, bool (*pfnValidation)(double) = nullptr, const std::string &strValidationErrorMessage = "");

    /**
     * @brief Displays menu options and retrieves the user's menu selection.
     *
     * @tparam N Number of menu options in the array.
     * @param arrMenuOptions Array containing menu option strings.
     * @return The selected menu option number (1-based index).
     */
    template <size_t N>
    int GetMenuChoice(const std::array<std::string, N> &arrMenuOptions)
    {
        PrintMessage("Menu options", RESPONSE_STATUS::RS_HEADER);
        int nCount = 1;
        for (const std::string &option : arrMenuOptions)
        {
            std::cout << nCount << ") " << option << std::endl;
            nCount++;
        }

        while (true)
        {
            int nChoice = GetInteger("Enter your choice: ", IsPositiveNumber, "Please select a valid menu option.");
            if (nChoice >= 1 && nChoice <= static_cast<int>(arrMenuOptions.size()))
            {
                return nChoice;
            }

            PrintMessage("Please select a valid menu option.", RESPONSE_STATUS::RS_FAILURE);
        }
    }

    /**
     * @brief Displays tabular data in a formatted table structure.
     *
     * @tparam T Type of data stored in the input vector.
     * @tparam Func Callable type that converts a T object into
     *         std::vector<std::string> representing a table row.
     *
     * @param headers List of column headers.
     * @param data Vector of data items to display.
     * @param selector Function/lambda that converts each item into a row.
     */
    template <typename T, typename Func>
    void PrintTable(const std::vector<std::string> &headers, const std::vector<T> &data, Func selector)
    {
        std::vector<std::vector<std::string>> rows;
        rows.reserve(data.size());

        for (const T &item : data)
        {
            rows.push_back(selector(item));
        }

        std::vector<size_t> columnWidths(headers.size());

        for (size_t i = 0; i < headers.size(); ++i)
        {
            columnWidths[i] = headers[i].length();
        }

        for (const auto &row : rows)
        {
            for (size_t i = 0; i < row.size(); ++i)
            {
                columnWidths[i] = std::max(columnWidths[i], row[i].length());
            }
        }

        for (auto &width : columnWidths)
        {
            width += 3;
        }

        for (size_t i = 0; i < headers.size(); ++i)
        {
            std::cout << std::left << std::setw(columnWidths[i]) << headers[i];
        }

        std::cout << '\n';

        for (size_t i = 0; i < headers.size(); ++i)
        {
            std::cout << std::string(columnWidths[i], '-');
        }

        std::cout << '\n';

        for (const auto &row : rows)
        {
            for (size_t i = 0; i < row.size(); ++i)
            {
                std::cout << std::left << std::setw(columnWidths[i]) << row[i];
            }

            std::cout << '\n';
        }
    }
}