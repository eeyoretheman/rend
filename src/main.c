#include <stdio.h>
#include <stdlib.h>
#include <errno.h>

#define BUFFER_SIZE 65536

int parse_size(const char *string, unsigned long long *result)
{
	char *end_pointer = NULL;
	unsigned long long parsed_value = 0;

	errno = 0;
	parsed_value = strtoull(string, &end_pointer, 0);

	if (errno != 0)
	{
		return 0;
	}

	if (end_pointer == string)
	{
		return 0;
	}

	if (*end_pointer != '\0')
	{
		return 0;
	}

	*result = parsed_value;
	return 1;
}

int main(int argc, char **argv)
{
	/*
	 * rend <FILE_1> <OFFSET_1> <LENGTH_1> <FILE_2> <OFFSET_2> <LENGTH_2>
	 */
	if ((argc - 1) % 3 != 0)
	{
		fprintf(
		    stderr,
		    "For each <FILE>, an <OFFSET> and <LENGTH> must be provided.\n"
		);

		return EXIT_FAILURE;
	}

	unsigned char buffer[BUFFER_SIZE];

	int argument_index = 1;

	while (argument_index < argc)
	{
		const char *file_name = argv[argument_index];
		const char *offset_string = argv[argument_index + 1];
		const char *length_string = argv[argument_index + 2];

		FILE *input_file = fopen(file_name, "rb");

		if (input_file == NULL)
		{
			perror(file_name);

			return EXIT_FAILURE;
		}

		unsigned long long slice_offset = 0;
		unsigned long long slice_length = 0;

		int offset_ok = parse_size(offset_string, &slice_offset);
		int length_ok = parse_size(length_string, &slice_length);

		if (!offset_ok || !length_ok) {
			fprintf(stderr, "Invalid offset or length\n");
			fclose(input_file);

			return EXIT_FAILURE;
		}

		int seek_result = fseek(
		    input_file,
		    slice_offset,
		    SEEK_SET
		);

		if (seek_result != 0) {
			perror("fseek");
			fclose(input_file);
			return EXIT_FAILURE;
		}

		while (slice_length > 0) {
			size_t bytes_requested = BUFFER_SIZE;

			if (slice_length < BUFFER_SIZE) {
				bytes_requested = slice_length;
			}

			size_t bytes_read = fread(
			    buffer,
			    1,
			    bytes_requested,
			    input_file
			);

			if (bytes_read == 0) {
				if (ferror(input_file)) {
					perror("fread");
				}

				break;
			}

			fwrite(buffer, 1, bytes_read, stdout);
			slice_length -= bytes_read;
		}

		fclose(input_file);
		argument_index += 3;
	}

	return EXIT_SUCCESS;
}
