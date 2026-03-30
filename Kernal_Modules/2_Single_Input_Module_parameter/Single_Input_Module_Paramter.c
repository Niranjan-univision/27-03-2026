/* File Name :- Single Input Module Parameter
 * File Description :- It takes input from the user while inserting the module and prints on dmesg
 */

//Step 1: include the headers

#include <linux/init.h> // <-- contains the init and deinit functinality
#include <linux/module.h> // <-- contains it make as module
#include <linux/stat.h>
			  
#define DRIVER_NAME "Module_param"

// To take argument as parameter we need to include a header file
//Step 2: Include header for module parameter

#include <linux/moduleparam.h> //<--- to take parametr as input for module

//Step 3: Create a variable for input
int param_var = 0;

//Step 4: Register the variable 
//module_name(name_var, type , permission)

module_param(param_var, int, S_IRUSR | S_IWUSR);


//step 10: Define Display function
static void display(void)
{
	pr_info("%s:Parameter Value = %d\n", DRIVER_NAME,param_var);
}


//Step 5: init the module 
/* Functin Name:- message_init
 * Function Paramertes :- none
 * Function Description :- when user calles insmod then this function gets inserted to register capbility of kerenel
 */
static int __init message_init(void)
{
	//Print to kmesg
	pr_info("%s: Module Loaded\n", DRIVER_NAME);
	
	//Display the value passed by the user while inserting
	display();

	//return
	return 0;
}

//STEP 6 : EXIT THE MODULE
/* Function Name :- message_exit
 * Functin Parameter :- None
 * Function Description :- it exits the module and cleans the resources allocated
 */
static void __exit message_exit(void)
{
	pr_info("%s: GoodBye from Kernel Moduel\n", DRIVER_NAME);
}

//STEP 7: MODULE META DATA ADDITION
MODULE_LICENSE("GPL");
MODULE_AUTHOR("Niranjan");
MODULE_DESCRIPTION("Module that takes input parameter from user");
MODULE_VERSION("1.0");

//step 8: register init and exit fucntion
module_init(message_init);
module_exit(message_exit);


