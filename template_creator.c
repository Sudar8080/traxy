#include <cjson/cJSON.h>

int manage_json(file_name) {
    cJSON *default_conf(void)
    {
	cJSON *root = cJSON_CreateObject();

	cJSON_AddItemToObject(root, "log", create_log());
	cJSON_AddItemToObject(root, "inbounds", create_inbounds());
	cJSON_AddItemToObject(root, "outbounds", create_outbounds());
	cJSON_AddItemToObject(root, "routing", create_routing());

	return root;
    }

    cJSON *create_log(void)
    {
	cJSON *log = cJSON_CreateObject();

	cJSON_AddStringToObject(log, "loglevel", "none");

	return log;
    }
    

    cJSON *create_inbounds(sni, port, con_type)
}
