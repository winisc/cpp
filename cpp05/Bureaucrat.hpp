/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Bureaucrat.hpp                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wini <wini@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/20 18:02:34 by wini              #+#    #+#             */
/*   Updated: 2026/11/21 09:46:44 by wini             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef BUREAUCRAT_HPP
# define BUREAUCRAT_HPP

#include <exception>
# include <iostream>
# include <string>

class Bureaucrat
{
private:
    const std::string	name;
    int                 grade;
public:
    Bureaucrat(void);
    Bureaucrat(const std::string &name, int grade);
	Bureaucrat(const Bureaucrat &other);
	Bureaucrat &operator=(const Bureaucrat &other);
	~Bureaucrat(void);

    const std::string &getName(void) const;
    int               getGrade(void) const;
	void	          incrementGrade(void);
	void	          decrementGrade(void);

    class GradeTooHighException : public std::exception
    {
        public:
            virtual const char	*what() const throw()
            {
                return ("The grade is too high");
            }
    };

    class GradeTooLowException : public std::exception
    {
        public:
            virtual const char	*what() const throw()
            {
                return ("The grade is too low");
            }
    };
};

std::ostream	&operator<<(std::ostream &os, const Bureaucrat &b);

#endif
