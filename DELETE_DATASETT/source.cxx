#include"header.hxx"

int DELETE_DATASETT_register_callbacks()

{
	int status = ITK_ok;

	status = CUSTOM_register_exit("DELETE_DATASETT", "USER_init_module", (CUSTOM_EXIT_ftn_t)costom);

	return status;
}

int costom(int* n, va_list list) {

	int status = ITK_ok;

	status = EPM_register_action_handler("Delete-Datasett", "Delete PDF assigned to attachment", (EPM_action_handler_t)del_set);

	return status;

}

int del_set(EPM_action_message_t msg)
{
	int status = ITK_ok;

	tag_t root_task = NULLTAG;
	status = EPM_ask_root_task(msg.task, &root_task);

	int count = 0;
	scoped_smptr<tag_t>attachments;
	status = EPM_ask_attachments(root_task, EPM_target_attachment, &count, &attachments);

	for (int i = 0; i < count; i++)
	{

		int sec_count = 0;
		scoped_smptr<tag_t> secondary_list;
		status = GRM_list_secondary_objects_only(attachments[i], NULLTAG, &sec_count, &secondary_list);

		if (sec_count > 1)
		{
			for (int j = 0; j < sec_count; j++)
			{
				scoped_smptr<char>value;
				status = AOM_ask_value_string(secondary_list[j], "object_type", &value);

				if (tc_strcmp(value.get(), "ItemRevision Master") == 0)
				{
					continue;
				}
				else
				{
					int count;
					scoped_smptr<tag_t>relation_list;
					status = GRM_list_relations(attachments[i], secondary_list[j], NULLTAG, NULLTAG, &count, &relation_list);
					status = GRM_delete_relation(relation_list[0]);
				}

			}
		}


	}


	return status;
}





