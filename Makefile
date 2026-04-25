# =============================================================================
#  Makefile
#  OWNER: [ostouayr]
#
#  Subject IV requires NAME, all, clean, fclean, re. C++98, -Wall -Wextra -Werror.
# =============================================================================

NAME      := webserv

CXX       := c++
CXXFLAGS  := -Wall -Wextra -Werror -std=c++98 -Iincludes
LDFLAGS   :=

# ----- Sources, grouped by owner ---------------------------------------------

# [ostouayr]
SRCS_OSTOUAYR := \
	src/main.cpp \
	src/config/Config.cpp \
	src/config/ConfigParser.cpp \
	src/net/FdRegistry.cpp \
	src/net/Socket.cpp \
	src/net/Connection.cpp \
	src/net/EventLoop.cpp

# [ilelmahi]
SRCS_ILELMAHI := \
	src/http/Request.cpp \
	src/http/Response.cpp \
	src/http/RequestParser.cpp \
	src/http/ResponseSerializer.cpp \
	src/http/MimeTypes.cpp \
	src/http/ErrorPages.cpp \
	src/http/ChunkedDecoder.cpp \
	src/http/MultipartParser.cpp

# [oachbani]
SRCS_OACHBANI := \
	src/app/Router.cpp \
	src/app/StaticHandler.cpp \
	src/app/UploadHandler.cpp \
	src/app/DeleteHandler.cpp \
	src/app/Autoindex.cpp \
	src/app/RedirectHandler.cpp \
	src/cgi/CgiSession.cpp \
	src/cgi/CgiExecutor.cpp

SRCS := $(SRCS_OSTOUAYR) $(SRCS_ILELMAHI) $(SRCS_OACHBANI)
OBJS := $(SRCS:.cpp=.o)
DEPS := $(OBJS:.o=.d)

# ----- Rules ------------------------------------------------------------------

all: $(NAME)

$(NAME): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $(OBJS) $(LDFLAGS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -MMD -MP -c $< -o $@

clean:
	rm -f $(OBJS) $(DEPS)

fclean: clean
	rm -f $(NAME)

re: fclean all

-include $(DEPS)

.PHONY: all clean fclean re
