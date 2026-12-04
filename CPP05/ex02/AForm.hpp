/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   AForm.hpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: malavaud <malavaud@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/27 10:16:05 by malavaud          #+#    #+#             */
/*   Updated: 2026/12/04 12:53:44 by malavaud         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef AFORM_HPP
#define AFORM_HPP

#include <string>
#include <iostream>
#include "Bureaucrat.hpp"

class AForm
{
    private :
        const std::string   name;
        bool                isSigned;
        const int           gradeToSign;
        const int           gradeToExecute;

    public :
        AForm();
        AForm(const std::string &name, int gradeToSign, int gradeToExecute);
        AForm(const AForm &other);
        AForm &operator=(const AForm &other);
        virtual ~AForm();

        std::string getName() const;
        bool        getIsSigned() const;
        int         getGradeToSign() const;
        int         getGradeToExecute() const;

        virtual void executeAction() const = 0;

        void beSigned(const Bureaucrat &bureaucrat);
        void execute(const Bureaucrat &executor) const;

        class GradeTooHighException : public std::exception
        {
            public :
                const char *what() const throw();
        };

        class GradeTooLowException : public std::exception
        {
            public :
                const char *what() const throw();
        };

        class FormNotSignedException : public std::exception
        {
            public :
                const char *what() const throw();
        };
};

std::ostream &operator<<(std::ostream &out, const AForm &form);

#endif
