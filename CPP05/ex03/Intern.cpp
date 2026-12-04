/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Intern.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: malavaud <malavaud@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 13:22:22 by malavaud          #+#    #+#             */
/*   Updated: 2026/12/04 13:56:38 by malavaud         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Intern.hpp"
#include "AForm.hpp"
#include "ShrubberyCreationForm.hpp"
#include "RobotomyRequestForm.hpp"
#include "PresidentialPardonForm.hpp"

static AForm *createShrubbery(const std::string &target)
{
	return (new ShrubberyCreationForm(target));
}

static AForm *createRobotomy(const std::string &target)
{
	return (new RobotomyRequestForm(target));
}

static AForm *createPresidential(const std::string &target)
{
	return (new PresidentialPardonForm(target));
}

Intern::Intern()
{
	
}

Intern::Intern(const Intern &other)
{
	(void)other;
}

Intern &Intern::operator=(const Intern &other)
{
	(void)other;
	return (*this);
}

Intern::~Intern()
{

}

AForm *Intern::makeForm(const std::string &formName,
						const std::string &target)
{
	typedef AForm *(*FormCreator)(const std::string &);

	struct FormInfo
	{
		std::string name;
		FormCreator creator;
	};

	FormInfo forms[3] =
	{
		{"shrubbery creation", createShrubbery},
		{"robotomy request", createRobotomy},
		{"presidential pardon", createPresidential}
	};
	if (forms[0].name == formName)
	{
		std::cout << "Intern creates " << formName << std::endl;
		return (forms[0].creator(target));
	}

	if (forms[1].name == formName)
	{
		std::cout << "Intern creates " << formName << std::endl;
		return (forms[1].creator(target));
	}

	if (forms[2].name == formName)
	{
		std::cout << "Intern creates " << formName << std::endl;
		return (forms[2].creator(target));
	}

	std::cout << "Intern cannot create " << formName
		<< " because this form does not exist." << std::endl;

	return (NULL);
}