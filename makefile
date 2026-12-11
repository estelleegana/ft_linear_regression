#nom de l'executable
NAME_train = train
NAME_predict = predict
CC = c++
FLAGS = -std=c++20 -Wall -Wextra -Werror -g -fsanitize=address 
SRC_train = train.cpp 
SRC_predict = predict.cpp

OBJ_train = $(SRC_train:.cpp=.o)
OBJ_predict = $(SRC_predict:.cpp=.o)

all: $(NAME_train) $(NAME_predict)

#pour creer les executables, faut deja avoir les objets, puis les compiler et nommer en output l'executable
$(NAME_train) : $(OBJ_train)
	$(CC) $(FLAGS) $(OBJ_train) -o $(NAME_train)

$(NAME_predict) : $(OBJ_predict)
	$(CC) $(FLAGS) $(OBJ_predict) -o $(NAME_predict)

#pour creer les objs, faut deja avoir les fichiers sources .cpp, puis compiler sans linker ce qui est à droite de ":" et nommer en output ac ce qui est à gauche
%.o: %.cpp
	$(CC) $(FLAGS) -c $< -o $@ 

clean:
	rm -rf $(OBJ_predict) $(OBJ_train)

fclean: clean
	rm -rf $(NAME_predict) $(NAME_train) thetas.csv

re: fclean all