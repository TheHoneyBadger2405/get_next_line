/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dmadeira <dmadeira@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 19:52:34 by dmadeira          #+#    #+#             */
/*   Updated: 2026/12/02 20:00:31 by dmadeira         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

int main(void)
{
	int fd = open("test_normal.txt", O_RDONLY);

	char *line = get_next_line(fd);
	free(line);
	line = get_next_line(fd);
	free(line);
	line = get_next_line(fd);
	free(line);
	line = get_next_line(fd);
	free(line);
	line = get_next_line(fd);
	free(line);
	line = get_next_line(fd);
	free(line);
	line = get_next_line(fd);
	free(line);
	line = get_next_line(fd);
	free(line);
	line = get_next_line(fd);
	free(line);
	line = get_next_line(fd);
	free(line);
	line = get_next_line(fd);
	free(line);
	line = get_next_line(fd);
	free(line);
	line = get_next_line(fd);
	free(line);
	line = get_next_line(fd);
	free(line);
	line = get_next_line(fd);
	free(line);
	line = get_next_line(fd);
	free(line);
	line = get_next_line(fd);
	free(line);
	line = get_next_line(fd);
	free(line);
	line = get_next_line(fd);
	free(line);
	line = get_next_line(fd);
	free(line);
	line = get_next_line(fd);
	free(line);

	return 0;
}


//static int	g_tests = 0;
//static int	g_failed = 0;

//static void	check_line(int fd, const char *expected, const char *test)
//{
//	char	*line;
//	int		ok;

//	line = get_next_line(fd);
//	if (!expected)
//		ok = (line == NULL);
//	else
//		ok = (line && strcmp(line, expected) == 0);
//	printf("[%s] %s\n", ok ? "PASS" : "FAIL", test);
//	if (!ok)
//	{
//		g_failed++;
//		printf("  Expected: %s", expected ? expected : "NULL\n");
//		printf("  Got:      %s", line ? line : "NULL\n");
//	}
//	g_tests++;
//	free(line);
//}

//static void	test_single_fd(void)
//{
//	int	fd;

//	printf("\n=== SINGLE FD TESTS ===\n");
//	fd = open("test_normal.txt", O_RDONLY);
//	if (fd < 0)
//		return (perror("test_normal.txt"));
//	check_line(fd, "First line\n", "Normal line 1");
//	check_line(fd, "Second line\n", "Normal line 2");
//	check_line(fd, "Third line\n", "Normal line 3");
//	check_line(fd, NULL, "EOF after final newline");
//	check_line(fd, NULL, "Repeated call after EOF");
//	close(fd);
//}

//static void	test_edge_cases(void)
//{
//	int	fd;

//	printf("\n=== EDGE CASE TESTS ===\n");
//	fd = open("test_empty.txt", O_RDONLY);
//	if (fd >= 0)
//	{
//		check_line(fd, NULL, "Empty file");
//		close(fd);
//	}
//	fd = open("test_no_newline.txt", O_RDONLY);
//	if (fd >= 0)
//	{
//		check_line(fd, "No newline at EOF", "File without final newline");
//		check_line(fd, NULL, "EOF without final newline");
//		close(fd);
//	}
//	fd = open("test_newlines.txt", O_RDONLY);
//	if (fd >= 0)
//	{
//		check_line(fd, "\n", "Only newline - line 1");
//		check_line(fd, "\n", "Only newline - line 2");
//		check_line(fd, "\n", "Only newline - line 3");
//		check_line(fd, NULL, "EOF after consecutive newlines");
//		close(fd);
//	}
//	fd = open("test_long.txt", O_RDONLY);
//	if (fd >= 0)
//	{
//		check_line(fd,
//			"This is a very long line used to test buffer boundaries. "
//		"It should work even if BUFFER_SIZE is smaller than the line.\n",
//		"Line longer than buffer");
//		check_line(fd, "Short line\n", "Line after long line");
//		close(fd);
//	}
//}

//static void	test_multiple_fds(void)
//{
//	int	fd1;
//	int	fd2;
//	int	fd3;

//	printf("\n=== MULTIPLE FD TESTS ===\n");
//	fd1 = open("test_a.txt", O_RDONLY);
//	fd2 = open("test_b.txt", O_RDONLY);
//	fd3 = open("test_c.txt", O_RDONLY);
//	if (fd1 < 0 || fd2 < 0 || fd3 < 0)
//	{
//		perror("Opening multiple test files");
//		return ;
//	}
//	check_line(fd1, "A1\n", "FD A - first call");
//	check_line(fd2, "B1\n", "FD B - first call");
//	check_line(fd3, "C1\n", "FD C - first call");
//	check_line(fd1, "A2\n", "FD A - second call");
//	check_line(fd3, "C2\n", "FD C - second call");
//	check_line(fd2, "B2\n", "FD B - second call");
//	check_line(fd1, "A3\n", "FD A - third call");
//	check_line(fd2, NULL, "FD B - EOF");
//	check_line(fd3, "C3\n", "FD C - third call");
//	check_line(fd1, NULL, "FD A - EOF");
//	check_line(fd3, NULL, "FD C - EOF");
//	close(fd1);
//	close(fd2);
//	close(fd3);
//}

//static void	test_invalid_fd(void)
//{
//	printf("\n=== INVALID FD TEST ===\n");
//	check_line(-1, NULL, "Negative FD");
//}

//int	main(void)
//{
//	printf("================================\n");
//	printf("       GET NEXT LINE TESTER\n");
//	printf("================================\n");
//	test_single_fd();
//	test_edge_cases();
//	test_multiple_fds();
//	test_invalid_fd();
//	printf("\n================================\n");
//	printf("Tests: %d | Failed: %d | Passed: %d\n",
//		g_tests, g_failed, g_tests - g_failed);
//	printf("================================\n");
//	return (g_failed != 0);
//}
