/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: malavaud <malavaud@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/17 14:47:04 by malavaud          #+#    #+#             */
/*   Updated: 2026/12/17 10:33:36 by malavaud         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Intern.hpp"
#include "AForm.hpp"
#include <iostream>

int main()
{
    Intern intern;

    AForm *form1 = intern.makeForm("shrubbery creation", "Garden");
    AForm *form2 = intern.makeForm("robotomy request", "Bender");
    AForm *form3 = intern.makeForm("presidential pardon", "Arthur");

    if (form1)
        std::cout << *form1 << std::endl;
    if (form2)
        std::cout << *form2 << std::endl;
    if (form3)
        std::cout << *form3 << std::endl;

    delete form1;
    delete form2;
    delete form3;

    return (0);
}
