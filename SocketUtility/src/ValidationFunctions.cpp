#include "ValidationFunctions.hpp"

/**
 * @brief Checks whether the given year is within a valid range.
 *
 * @param nYear The year value to validate.
 * @return true if the year is between 1 and 9999, otherwise false.
 */
bool IsValidYear(int nYear)
{
    return (nYear >= 1) && (nYear <= 9999);
}

/**
 * @brief Checks whether the given number is positive.
 *
 * @param nNumber The number to validate.
 * @return true if the number is greater than 0, otherwise false.
 */
bool IsPositiveNumber(int nNumber)
{
    return nNumber > 0;
}