NAME   := vogga1
CFLAGS := -Wall -Wextra -O2 -g $(addprefix -I,$(shell find include -type d))
HDRS   := $(shell find include -name '*.h')
OBJS   := $(patsubst src/%.c,bin/%.o,$(shell find src -name '*.c'))

all: $(NAME)

$(NAME): $(OBJS)
	@$(CC) $^ -o $@

# Un .h modifié recompile tout
bin/%.o: src/%.c $(HDRS)
	@mkdir -p $(@D)
	@$(CC) $(CFLAGS) -c $< -o $@

run: $(NAME)
	@./$(NAME)

clean:
	@rm -rf bin

fclean: clean
	@rm -f $(NAME)

re: fclean
	@$(MAKE) --no-print-directory all

.PHONY: all run clean fclean re
