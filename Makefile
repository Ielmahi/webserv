# =============================================================================
#  Makefile
#  OWNER: [ostouayr]
#  NOTE: every source file listed below is tagged with its owner so that each
#        teammate knows what belongs to them at a glance.
# =============================================================================

NAME        := webserv

CXX         := c++
CXXFLAGS    := -Wall -Wextra -Werror -std=c++98 -Iincludes
DEPFLAGS    := -MMD -MP

# ---------- SOURCES ---------------------------------------------------------

# [ostouayr] entry point + signal handling
SRCS_OSTOUAYR_ENTRY := \
	src/main.cpp

# [ostouayr] configuration parsing and data
SRCS_OSTOUAYR_CONFIG := \
	src/config/Config.cpp \
	src/config/ConfigParser.cpp

# [ostouayr] transport layer + event loop
SRCS_OSTOUAYR_NET := \
	src/net/FdRegistry.cpp \
	src/net/Socket.cpp \
	src/net/Connection.cpp \
	src/net/EventLoop.cpp

# [ilelmahi] HTTP protocol
SRCS_ILELMAHI_HTTP := \
	src/http/Request.cpp \
	src/http/Response.cpp \
	src/http/RequestParser.cpp \
	src/http/ResponseSerializer.cpp \
	src/http/MimeTypes.cpp \
	src/http/ErrorPages.cpp \
	src/http/ChunkedDecoder.cpp \
	src/http/MultipartParser.cpp

# [oachbani] routing + application handlers
SRCS_OACHBANI_APP := \
	src/app/Router.cpp \
	src/app/StaticHandler.cpp \
	src/app/UploadHandler.cpp \
	src/app/DeleteHandler.cpp \
	src/app/Autoindex.cpp \
	src/app/RedirectHandler.cpp

# [oachbani] CGI subsystem
SRCS_OACHBANI_CGI := \
	src/cgi/CgiSession.cpp \
	src/cgi/CgiExecutor.cpp

SRCS := \
	$(SRCS_OSTOUAYR_ENTRY) \
	$(SRCS_OSTOUAYR_CONFIG) \
	$(SRCS_OSTOUAYR_NET) \
	$(SRCS_ILELMAHI_HTTP) \
	$(SRCS_OACHBANI_APP) \
	$(SRCS_OACHBANI_CGI)

OBJDIR := build
OBJS   := $(patsubst src/%.cpp,$(OBJDIR)/%.o,$(SRCS))
DEPS   := $(OBJS:.o=.d)

# ---------- RULES -----------------------------------------------------------

all: $(NAME)

$(NAME): $(OBJS)
	$(CXX) $(CXXFLAGS) $(OBJS) -o $(NAME)

$(OBJDIR)/%.o: src/%.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) $(DEPFLAGS) -c $< -o $@

clean:
	rm -rf $(OBJDIR)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re

-include $(DEPS)
