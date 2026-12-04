/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wini <wini@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/20 18:02:34 by wini              #+#    #+#             */
/*   Updated: 2026/11/22 11:23:52 by wini             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#include "Bureaucrat.hpp"

static void	title(const std::string &s)
{
	std::cout << "\n===== " << s << " =====" << std::endl;
}

int	main(void)
{
	title("1. valid grade (75)");
	try
	{
		Bureaucrat b("Bob", 75);
		std::cout << b << std::endl;
	}
	catch (std::exception &e)
	{
		std::cout << "Exception: " << e.what() << std::endl;
	}

	title("2. high limit (1)");
	try
	{
		Bureaucrat b("Top", 1);
		std::cout << b << std::endl;
	}
	catch (std::exception &e)
	{
		std::cout << "Exception: " << e.what() << std::endl;
	}

	title("3. low limit (150)");
	try
	{
		Bureaucrat b("Low", 150);
		std::cout << b << std::endl;
	}
	catch (std::exception &e)
	{
		std::cout << "Exception: " << e.what() << std::endl;
	}

	title("4. grade 0 (expected: too high)");
	try
	{
		Bureaucrat b("Zero", 0);
		std::cout << b << std::endl;
	}
	catch (Bureaucrat::GradeTooHighException &e)
	{
		std::cout << "GradeTooHigh: " << e.what() << std::endl;
	}
	catch (Bureaucrat::GradeTooLowException &e)
	{
		std::cout << "GradeTooLow: " << e.what() << std::endl;
	}

	title("5. grade 151 (expected: too low)");
	try
	{
		Bureaucrat b("Over", 151);
		std::cout << b << std::endl;
	}
	catch (Bureaucrat::GradeTooHighException &e)
	{
		std::cout << "GradeTooHigh: " << e.what() << std::endl;
	}
	catch (Bureaucrat::GradeTooLowException &e)
	{
		std::cout << "GradeTooLow: " << e.what() << std::endl;
	}

	title("6. well outside the range (-5 and 1000)");
	try
	{
		Bureaucrat b("Neg", -5);
		std::cout << b << std::endl;
	}
	catch (std::exception &e)
	{
		std::cout << "Exception: " << e.what() << std::endl;
	}
	try
	{
		Bureaucrat b("Big", 1000);
		std::cout << b << std::endl;
	}
	catch (std::exception &e)
	{
		std::cout << "Exception: " << e.what() << std::endl;
	}

	title("7. default constructor");
	try
	{
		Bureaucrat b;
		std::cout << b << std::endl;
	}
	catch (std::exception &e)
	{
		std::cout << "Exception: " << e.what() << std::endl;
	}

	title("8. incrementGrade on a regular grade (75 -> 74)");
	try
	{
		Bureaucrat b("Inc", 75);
		std::cout << "before: " << b << std::endl;
		b.incrementGrade();
		std::cout << "after:  " << b << std::endl;
	}
	catch (std::exception &e)
	{
		std::cout << "Exception: " << e.what() << std::endl;
	}

	title("9. decrementGrade on a regular grade (75 -> 76)");
	try
	{
		Bureaucrat b("Dec", 75);
		std::cout << "before: " << b << std::endl;
		b.decrementGrade();
		std::cout << "after:  " << b << std::endl;
	}
	catch (std::exception &e)
	{
		std::cout << "Exception: " << e.what() << std::endl;
	}

	title("10. incrementGrade on grade 1 (expected: too high)");
	try
	{
		Bureaucrat b("Top", 1);
		b.incrementGrade();
		std::cout << "should not reach here: " << b << std::endl;
	}
	catch (Bureaucrat::GradeTooHighException &e)
	{
		std::cout << "GradeTooHigh: " << e.what() << std::endl;
	}
	catch (Bureaucrat::GradeTooLowException &e)
	{
		std::cout << "GradeTooLow: " << e.what() << std::endl;
	}

	title("11. decrementGrade on grade 150 (expected: too low)");
	try
	{
		Bureaucrat b("Low", 150);
		b.decrementGrade();
		std::cout << "should not reach here: " << b << std::endl;
	}
	catch (Bureaucrat::GradeTooHighException &e)
	{
		std::cout << "GradeTooHigh: " << e.what() << std::endl;
	}
	catch (Bureaucrat::GradeTooLowException &e)
	{
		std::cout << "GradeTooLow: " << e.what() << std::endl;
	}

	title("12. grade is unchanged after the exception");
	{
		Bureaucrat top("Top", 1);
		Bureaucrat low("Low", 150);

		try
		{
			top.incrementGrade();
		}
		catch (std::exception &e)
		{
			std::cout << "Exception: " << e.what() << std::endl;
		}
		std::cout << top << std::endl;

		try
		{
			low.decrementGrade();
		}
		catch (std::exception &e)
		{
			std::cout << "Exception: " << e.what() << std::endl;
		}
		std::cout << low << std::endl;
	}

	title("13. copy constructor (copy is independent)");
	try
	{
		Bureaucrat b1("Original", 50);
		Bureaucrat b2(b1);

		std::cout << "b1: " << b1 << std::endl;
		std::cout << "b2: " << b2 << std::endl;
		b1.incrementGrade();
		std::cout << "after b1.incrementGrade()" << std::endl;
		std::cout << "b1: " << b1 << std::endl;
		std::cout << "b2: " << b2 << std::endl;
	}
	catch (std::exception &e)
	{
		std::cout << "Exception: " << e.what() << std::endl;
	}

	title("14. copy assignment (grade copied, name kept)");
	try
	{
		Bureaucrat b1("Alice", 10);
		Bureaucrat b2("Bob", 100);

		std::cout << "before: " << b1 << " | " << b2 << std::endl;
		b2 = b1;
		std::cout << "after:  " << b1 << " | " << b2 << std::endl;
	}
	catch (std::exception &e)
	{
		std::cout << "Exception: " << e.what() << std::endl;
	}

	title("15. self-assignment");
	try
	{
		Bureaucrat b1("Self", 42);
		Bureaucrat &ref = b1;

		b1 = ref;
		std::cout << b1 << std::endl;
	}
	catch (std::exception &e)
	{
		std::cout << "Exception: " << e.what() << std::endl;
	}

	title("16. catch by base class (std::exception)");
	try
	{
		Bureaucrat b("Base", 0);
		std::cout << b << std::endl;
	}
	catch (std::exception &e)
	{
		std::cout << "std::exception caught: " << e.what() << std::endl;
	}
	try
	{
		Bureaucrat b("Base", 151);
		std::cout << b << std::endl;
	}
	catch (std::exception &e)
	{
		std::cout << "std::exception caught: " << e.what() << std::endl;
	}

	title("17. specific catches, one handler per type");
	{
		int	grades[3] = {0, 75, 151};

		for (int i = 0; i < 3; i++)
		{
			try
			{
				Bureaucrat b("Multi", grades[i]);
				std::cout << "OK: " << b << std::endl;
			}
			catch (Bureaucrat::GradeTooHighException &e)
			{
				std::cout << "[high handler] grade " << grades[i] << ": " << e.what() << std::endl;
			}
			catch (Bureaucrat::GradeTooLowException &e)
			{
				std::cout << "[low handler]  grade " << grades[i] << ": " << e.what() << std::endl;
			}
		}
	}

	title("18. getName and getGrade after each operation");
	try
	{
		Bureaucrat b("Getter", 100);

		std::cout << "start:     " << b.getName() << " / " << b.getGrade() << std::endl;
		b.incrementGrade();
		std::cout << "increment: " << b.getName() << " / " << b.getGrade() << std::endl;
		b.decrementGrade();
		b.decrementGrade();
		std::cout << "2x decrem: " << b.getName() << " / " << b.getGrade() << std::endl;

		Bureaucrat copy(b);
		std::cout << "copy:      " << copy.getName() << " / " << copy.getGrade() << std::endl;
	}
	catch (std::exception &e)
	{
		std::cout << "Exception: " << e.what() << std::endl;
	}

	return (0);
}
