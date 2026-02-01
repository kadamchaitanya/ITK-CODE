#include<tc/tc_startup.h>
#include<tccore/custom.h>
#include<epm/epm.h>
#include<tccore/grm.h>
#include<bom/bom.h>
#include<bom/bomlines.h>
#include<bom/bom_attr.h>
#include<tc/emh.h>
#include<ae/dataset.h>
#include<fstream>
#include<base_utils/ScopedSmPtr.hxx>
#include<tccore/aom.h>
#include<tccore/aom_prop.h>
#include<fclasses/tc_string.h>
#include<tccore/tc_msg.h>
#include<sa/group.h>
#include<tc/folder.h>
#include<ae/dataset_msg.h>
#include<tccore/grm_msg.h>
using namespace std;
using namespace Teamcenter;


extern "C" {
	__declspec(dllexport) int DELETE_DATASETT_register_callbacks();
}
int costom(int* n, va_list list);
int del_set(EPM_action_message_t msg);