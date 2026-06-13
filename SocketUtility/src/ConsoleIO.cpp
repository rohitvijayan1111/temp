#include "ConsoleIO.hpp"
#include "ConsoleColors.hpp"
#include "ValidationFunctions.hpp"
#include <iostream>
#include <limits>

/**
 * @brief Prompts the user to enter an integer value and validates the input.
 *
 * @param strPrompt The message displayed to the user before taking input.
 * @param pfnValidation Pointer to a validation function that checks whether the entered
 * integer satisfies validation rules. Can be nullptr if no validation is required.
 * @param strValidationErrorMessage Error message displayed when validation fails.
 * @return A valid integer entered by the user.
 */
int ConsoleIO::GetInteger(const std::string &strPrompt, bool (*pfnValidation)(int), const std::string &strValidationErrorMessage)
{
    int nNumber = 0;
    while (true)
    {
        PrintMessage(strPrompt, RESPONSE_STATUS::RS_INFO);
        std::cin >> nNumber;

        if (std::cin.fail())
        {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            PrintMessage("Invalid Integer input. Enter a valid whole Number", RESPONSE_STATUS::RS_FAILURE);
            continue;
        }

        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        if (pfnValidation != nullptr && pfnValidation(nNumber) == false)
        {
            PrintMessage(strValidationErrorMessage, RESPONSE_STATUS::RS_FAILURE);
            continue;
        }

        return nNumber;
    }
}

/**
 * @brief Prompts the user to enter an double value and validates the input.
 *
 * @param strPrompt The message displayed to the user before taking input.
 * @param pfnValidation Pointer to a validation function that checks whether the entered
 * double satisfies validation rules. Can be nullptr if no validation is required.
 * @param strValidationErrorMessage Error message displayed when validation fails.
 * @return A valid double entered by the user.
 */
double ConsoleIO::GetDouble(const std::string &strPrompt, bool (*pfnValidation)(double), const std::string &strValidationErrorMessage)
{
    double nNumber = 0;
    while (true)
    {
        PrintMessage(strPrompt, RESPONSE_STATUS::RS_INFO);
        std::cin >> nNumber;

        if (std::cin.fail())
        {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            PrintMessage("Invalid Integer input. Enter a valid whole Number", RESPONSE_STATUS::RS_FAILURE);
            continue;
        }

        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        if (pfnValidation != nullptr && pfnValidation(nNumber) == false)
        {
            PrintMessage(strValidationErrorMessage, RESPONSE_STATUS::RS_FAILURE);
            continue;
        }

        return nNumber;
    }
}

/**
 * @brief Reads a string from user input with optional validation.
 *
 * @param strData Buffer to store the input string.
 * @param nBufferSize Size of the buffer.
 * @param strPrompt Message displayed to the user before input.
 * @param pfnValidation Optional validation function for the input string.
 * @param strValidationErrorMessage Error message displayed when validation fails.
 */
void ConsoleIO::GetString(char *strData, int nBufferSize, const std::string &strPrompt, bool (*pfnValidation)(char *),
                          const std::string &strValidationErrorMessage)
{
    while (true)
    {
        PrintMessage(strPrompt, RESPONSE_STATUS::RS_INFO);
        std::cin.getline(strData, nBufferSize);
        if (strData[0] == '\0')
        {
            PrintMessage("Input cannot be empty.", RESPONSE_STATUS::RS_FAILURE);
            continue;
        }

        if (std::cin.fail())
        {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            PrintMessage("Invalid Integer input. Enter a valid whole Number", RESPONSE_STATUS::RS_FAILURE);
            continue;
        }

        if (pfnValidation != nullptr && pfnValidation(strData) == false)
        {
            PrintMessage(strValidationErrorMessage, RESPONSE_STATUS::RS_FAILURE);
            continue;
        }

        return;
    }
}

/**
 * @brief Reads a validated string input from the user.
 *
 * Continuously prompts the user until a valid non-empty string is entered.
 * Optionally applies a custom validation function to the input.
 *
 * @param strPrompt Message displayed to the user before input.
 * @param pfnValidation Optional pointer to a validation function.
 *        If not null, the input is validated using this function.
 * @param strValidationErrorMessage Message displayed when validation fails.
 *
 * @return A valid, non-empty string that passes validation rules.
 */
std::string ConsoleIO::GetString(const std::string &strPrompt, bool (*pfnValidation)(const std::string &),
                                 const std::string &strValidationErrorMessage)
{
    while (true)
    {
        PrintMessage(strPrompt, RESPONSE_STATUS::RS_INFO);
        std::string strData;
        std::getline(std::cin, strData);

        if (strData.empty())
        {
            PrintMessage("Input cannot be empty.", RESPONSE_STATUS::RS_FAILURE);
            continue;
        }
        else if (pfnValidation != nullptr && pfnValidation(strData) == false)
        {
            PrintMessage(strValidationErrorMessage, RESPONSE_STATUS::RS_FAILURE);
            continue;
        }

        return strData;
    }
}

/**
 * @brief Displays a message on the console.
 *
 * @param strMessage The message to be printed.
 */
void ConsoleIO::PrintMessage(const std::string &strMessage, RESPONSE_STATUS enumResponseStatus)
{
    switch (enumResponseStatus)
    {
    case RESPONSE_STATUS::RS_SUCCESS:
        std::cout << ConsoleColor::GREEN;
        break;

    case RESPONSE_STATUS::RS_WARNING:
        std::cout << ConsoleColor::YELLOW;
        break;

    case RESPONSE_STATUS::RS_FAILURE:
        std::cout << ConsoleColor::RED;
        break;

    case RESPONSE_STATUS::RS_INFO:
        std::cout << ConsoleColor::BLUE;
        break;

    case RESPONSE_STATUS::RS_HEADER:
        std::cout << ConsoleColor::BRIGHT_BLUE;
    }

    std::cout << strMessage << ConsoleColor::RESET << std::endl;
}