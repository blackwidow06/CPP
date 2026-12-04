/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: malavaud <malavaud@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/17 14:47:04 by malavaud          #+#    #+#             */
/*   Updated: 2026/12/04 11:19:24 by malavaud         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Bureaucrat.hpp"
#include "ShrubberyCreationForm.hpp"
#include "RobotomyRequestForm.hpp"
#include "PresidentialPardonForm.hpp"
#include <iostream>
#include <cstdlib>
#include <ctime>

int main()
{
    Bureaucrat boss("Boss", 1);
    Bureaucrat employee("Employee", 50);
    Bureaucrat intern("Intern", 150);

    ShrubberyCreationForm shrubbery("home");
    RobotomyRequestForm robotomy("Bender");
    PresidentialPardonForm pardon("Arthur Dent");

    std::cout << "===== BUREAUCRATS =====" << std::endl;
    std::cout << boss << std::endl;
    std::cout << employee << std::endl;
    std::cout << intern << std::endl;

    std::cout << "\n===== FORMS =====" << std::endl;
    std::cout << shrubbery << std::endl;
    std::cout << robotomy << std::endl;
    std::cout << pardon << std::endl;

    std::cout << "\n===== SIGNING TESTS =====" << std::endl;

    boss.signForm(shrubbery);
    boss.signForm(robotomy);
    boss.signForm(pardon);

	PresidentialPardonForm impossible("Impossible");
	intern.signForm(impossible);

    std::cout << "\n===== EXECUTION TESTS =====" << std::endl;

    boss.executeForm(shrubbery);
    boss.executeForm(robotomy);
    boss.executeForm(pardon);

    std::cout << "\n===== INSUFFICIENT GRADE TEST =====" << std::endl;

    employee.executeForm(pardon);

    std::cout << "\n===== UNSIGNED FORM TEST =====" << std::endl;

    ShrubberyCreationForm unsignedForm("unsigned");
    boss.executeForm(unsignedForm);

    return (0);
}
