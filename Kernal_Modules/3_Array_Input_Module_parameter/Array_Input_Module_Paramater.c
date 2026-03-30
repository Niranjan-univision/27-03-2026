/* File Name :- Array Input Module Parameter
 * File Description :- Takes an Array as Input From user
 */

/* step 1: include header */
#include <linux/init.h>		// <--- For Init Module
#include <linux/module.h>	// <--- For Treating it as Module
#include <linux/stat.h>         // <--- For Permission of Variale
#include <linux/moduleparam.h>  // <--  For Module Parameter

/*Step 2: Module Metadata */
MODULE_LICENSE("GPL");
MODULE_AUTHOR("Niranjan");
MODULE_DESCRIPTION("Module which takes Array as Input");
MODULE_VERSION("1.0");

/*Step 3: Module Name defention */
#define MODULE_NAME "Array_Module_Param"

/*Step 4: Declare a Variable */
static int Param_Array[3] = {0 , 0 , 0};

/*Step 5: Register the Variable */
module_param_array(Param_Array, int , NULL ,S_IRUSR | S_IWUSR);

/*Step 6: write a Display Function */
static void Display(void)
{
	pr_info("%s: Paramater Value [0] = %d\n",MODULE_NAME,Param_Array[0]);
       	pr_info("%s: Paramater Value [1] = %d\n",MODULE_NAME,Param_Array[1]);
	pr_info("%s: Paramater Value [2] = %d\n",MODULE_NAME,Param_Array[2]);
}

/*Step 7: __Init Function */
/*Function Name :- Init Array_Module_param
 *Function Parameters : None
 *Function Description : Inits the Function which takes array as input
 */
static int __init Array_Module_Param(void)
{
	/* Print To kernel */
	pr_info("%s: Module Initlised\n",MODULE_NAME);

	/*Display Array */
	Display();

	/* return */
	return 0;
}

/* Step 8: __Exit Function */
static void __exit Array_Module_Param_Exit(void)
{
	/* Print To Console */
	pr_info("%s: Exiting From Array_Module_param_exit\n",MODULE_NAME);
}

/* Step 9: Register Init and Exit */
module_init(Array_Module_Param);
module_exit(Array_Module_Param_Exit);



