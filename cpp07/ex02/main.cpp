/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: djang <djang@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/28 21:16:31 by djang             #+#    #+#             */
/*   Updated: 2025/10/28 21:16:32 by djang            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#include <iostream>
#include "Array.hpp"

#define MAX_VAL 750
int main(int, char**)
{
    Array<int> numbers(MAX_VAL);
    int* mirror = new int[MAX_VAL];
    srand(time(NULL));
    for (int i = 0; i < MAX_VAL; i++)
    {
        const int value = rand();
        numbers[i] = value;
        mirror[i] = value;
    }
    //SCOPE
    {
        Array<int> tmp = numbers;
        Array<int> test(tmp);
    }

    for (int i = 0; i < MAX_VAL; i++)
    {
        if (mirror[i] != numbers[i])
        {
            std::cerr << "didn't save the same value!!" << std::endl;
            return 1;
        }
    }
    try
    {
        numbers[-2] = 0;
    }
    catch(const std::exception& e)
    {
        std::cerr << e.what() << '\n';
    }
    try
    {
        numbers[MAX_VAL] = 0;
    }
    catch(const std::exception& e)
    {
        std::cerr << e.what() << '\n';
    }

    for (int i = 0; i < MAX_VAL; i++)
    {
        numbers[i] = rand();
    }
    delete [] mirror;//
    return 0;
}

// Array<int> arr(5);
// const Array<int> carr(5);

// arr[0] = 10;      // 첫 번째 버전 호출 (수정 가능)
// int x = carr[0];  // 두 번째 버전 호출 (읽기만)
// carr[0] = 10;     // 컴파일 에러!



// int main() {
//     Array<int> original(3);
//     original[0] = 10;
//     original[1] = 20;
//     original[2] = 30;
    
//     std::cout << "Original address: " << &original[0] << std::endl;
    
//     // 복사 생성자 호출
//     Array<int> copy = original;
    
//     std::cout << "Copy address: " << &copy[0] << std::endl;
    
//     // 독립성 확인
//     copy[0] = 999;
    
//     std::cout << "Original[0]: " << original[0] << std::endl;  // 10 (변경 안됨)
//     std::cout << "Copy[0]: " << copy[0] << std::endl;          // 999
    
//     // 주소가 다르면 깊은 복사 성공!
//     if (&original[0] != &copy[0])
//         std::cout << "✅ Deep copy successful!" << std::endl;
    
//     return 0;
// }