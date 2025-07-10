/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   program.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nashena <nashena@student.42heilbronn.de    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/01 10:58:42 by nashena           #+#    #+#             */
/*   Updated: 2025/04/01 11:01:59 by nashena          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int main()
{
    // Test case 1: Character
    ft_printf("Character: %c\n", 'A'); // Expected output: Character: A

    // Test case 2: String
    ft_printf("String: %s, Character: %c\n", "Hello, world!"); // Expected output: String: Hello, world!

    // Test case 3: Integer
    ft_printf("Integer: %d\n", 12345); // Expected output: Integer: 12345

    // Test case 4: Unsigned integer
    ft_printf("Unsigned: %u\n", 4294967295); // Expected output: Unsigned: 4294967295

    // Test case 5: Pointer
    int x = 42;
    ft_printf("Pointer: %p\n", &x); // Expected output: Pointer: (address of x)

    // Test case 6: Hexadecimal (lowercase and uppercase)
    ft_printf("Hex (lower): %x\n", 255); // Expected output: Hex (lower): ff
    ft_printf("Hex (upper): %X\n", 255); // Expected output: Hex (upper): FF

    // Test case 7: Literal percent sign
    ft_printf("Percent sign: %%\n"); // Expected output: Percent sign: %

    // Test case 8: Mixed format
    ft_printf("Mixed: %c %s %d %u %p %x %X %%\n", 'A', "test", 123, 456, &x, 0xabcd, 0xABCD); 
    // Expected output: Mixed: A test 123 456 (address of x) abcd ABCD %

    return 0;
}