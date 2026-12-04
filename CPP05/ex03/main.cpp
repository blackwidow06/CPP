/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: malavaud <malavaud@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/17 14:47:04 by malavaud          #+#    #+#             */
/*   Updated: 2026/12/04 13:57:44 by malavaud         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#include "Bureaucrat.hpp"
#include "AForm.hpp"
#include "ShrubberyCreationForm.hpp"
#include "RobotomyRequestForm.hpp"
#include "PresidentialPardonForm.hpp"
#include "Intern.hpp"

#include <iostream>
#include <cstdlib>
#include <ctime>

int main()
{
    std::srand(std::time(NULL));

    Bureaucrat boss("Boss", 1);
    Bureaucrat employee("Employee", 50);
    Bureaucrat internBureaucrat("Intern", 150);

    std::cout << "===== BUREAUCRATS =====" << std::endl;
    std::cout << boss << std::endl;
    std::cout << employee << std::endl;
    std::cout << internBureaucrat << std::endl;

    std::cout << "\n===== INTERN TESTS =====" << std::endl;

    Intern someRandomIntern;

    std::cout << "\n--- Shrubbery Creation ---" << std::endl;

    AForm *shrubbery = someRandomIntern.makeForm(
        "shrubbery creation", "home");

    if (shrubbery)
    {
        boss.signForm(*shrubbery);
        boss.executeForm(*shrubbery);
        delete shrubbery;
    }

    std::cout << "\n--- Robotomy Request ---" << std::endl;

    AForm *robotomy = someRandomIntern.makeForm(
        "robotomy request", "Bender");

    if (robotomy)
    {
        boss.signForm(*robotomy);
        boss.executeForm(*robotomy);
        delete robotomy;
    }

    std::cout << "\n--- Presidential Pardon ---" << std::endl;

    AForm *pardon = someRandomIntern.makeForm(
        "presidential pardon", "Arthur Dent");

    if (pardon)
    {
        boss.signForm(*pardon);
        boss.executeForm(*pardon);
        delete pardon;
    }

    std::cout << "\n--- Unknown Form ---" << std::endl;

    AForm *unknown = someRandomIntern.makeForm(
        "unknown form", "Nobody");

    if (unknown)
        delete unknown;
    
    std::cout << "\n--- Insufficient Grade ---" << std::endl;

    AForm *restricted = someRandomIntern.makeForm(
        "presidential pardon", "Arthur Dent");
    
    if (restricted)
    {
        employee.signForm(*restricted);
        delete restricted;
    }
    return (0);
}
