#include <stdio.h>
#include <string.h>

int main() {
	char name[50]; //49 char + null

	int employee_id;
	float hours;

	printf("=== OwlTech Employee Registration ==\n");

	printf("Enter Your Name: ");
	fgets(name, sizeof(name), stdin);
	name[strcspn(name, "\n")] = '\0';

	printf("Enter Your Employee ID: ");
	scanf("%d", &employee_id);

	printf("Hours Worked This Week: ");
	scanf("%f", &hours);

	printf("\n--- Employee Summary ---\n");
	printf("Name: %s\n" , name);

	printf("ID: %d\n", employee_id);
	printf("Hours: %.2f\n", hours);

	return 0;
}
