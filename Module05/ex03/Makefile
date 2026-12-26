NAME = intern

CXX = c++
CXXFLAGS = -Wall -Wextra -Werror -std=c++98

SRCS = main.cpp Intern.cpp Bureaucrat.cpp AForm.cpp ShrubberyCreationForm.cpp \
       RobotomyRequestForm.cpp PresidentialPardonForm.cpp
OBJ_DIR = obj
OBJS = $(addprefix $(OBJ_DIR)/, $(SRCS:.cpp=.o))

all: $(NAME)

$(NAME): $(OBJS)
	$(CXX) $(CXXFLAGS) $(OBJS) -o $(NAME)

$(OBJ_DIR)/main.o $(OBJ_DIR)/Intern.o: Intern.hpp
$(OBJ_DIR)/Intern.o $(OBJ_DIR)/ShrubberyCreationForm.o: ShrubberyCreationForm.hpp
$(OBJ_DIR)/Intern.o $(OBJ_DIR)/RobotomyRequestForm.o: RobotomyRequestForm.hpp
$(OBJ_DIR)/Intern.o $(OBJ_DIR)/PresidentialPardonForm.o: PresidentialPardonForm.hpp

$(OBJ_DIR)/%.o: %.cpp Bureaucrat.hpp AForm.hpp | $(OBJ_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)

clean:
	rm -f $(OBJS)
	rm -fd $(OBJ_DIR)

fclean: clean
	rm -f $(NAME)

re: fclean
	$(MAKE) all

.PHONY: all clean fclean re
