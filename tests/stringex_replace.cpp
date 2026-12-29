#include "lpg2/stringex.h"

template <typename String>
bool check_replace(typename String::value_type a, typename String::value_type b)
{
    const String one(1, a), two(2, a), other(1, b), empty;
    String value = two + other + two;

    // Deleting a match must not skip the following character.
    if (&value.replace(one, empty) != &value || value != other)
        return false;

    // Do not search inside the text inserted by a replacement.
    String growing = two;
    growing.replace(one, two);
    if (growing != two + two)
        return false;

    // The needle may refer to the string being modified.
    String self = one;
    self.replace(self, empty);
    if (!self.empty())
        return false;

    String unchanged = one;
    unchanged.replace(empty, other);
    return unchanged == one;
}

int main()
{
    return check_replace<std::stringex>('a', 'b') &&
           check_replace<std::wstringex>(L'a', L'b') ? 0 : 1;
}
