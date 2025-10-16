#include "StudentService.cpp";

std::string g_strNameFile = "Data.txt";

student_service::student_service()
{
    this->node_head = NULL;
}

student_service::~student_service()
{
}

node_student* student_service::create_student(student* data)
{
    node_student* newNode = new node_student();
    newNode->data = data;
    newNode->next = NULL;
    return newNode;
}

student* student_service::split_data(const std::string& data, char delimiter)
{
    int id = 0;
    std::string name = "";
    int age = 0;
    float mark = 0;

    int count = 0;
    for (int i = 0; i < data.size(); i++)
    {
        if (data[i] == delimiter)
        {
            count++;
        }
    }
    int size_arr_data = count + 1;
    std::string* arr_data = new std::string[size_arr_data];

    int check = 0;
    for (int i = 0; i < data.size(); i++)
    {
        if (check == 0)
        {
            if (data[i] != delimiter)
            {
                arr_data[0] += data[i];
            }
        }
        if (check == 1)
        {
            if (data[i] != delimiter)
            {
                arr_data[1] += data[i];
            }
        }
        if (check == 2)
        {
            if (data[i] != delimiter)
            {
                arr_data[2] += data[i];
            }
        }
        if (check == 3)
        {
            if (data[i] != delimiter)
            {
                arr_data[3] += data[i];
            }
        }
        if (data[i] == delimiter)
        {
            check++;
        }
    }
    id = std::stoi(arr_data[0]);
    name = arr_data[1];
    age = std::stoi(arr_data[2]);
    mark = std::stof(arr_data[3]);
    student* new_student = new student(id, name, age, mark);
    return new_student;
}

void student_service::new_student(student* data)
{
    node_student* new_student = this->create_student(data);
    node_student* temp = this->node_head;

    if (this->node_head == NULL)
    {
        this->node_head = new_student;
        return;
    }

    while (temp->next != NULL)
    {
        temp = temp->next;
    }

    temp->next = new_student;
}

void student_service::load_data()
{
    std::ifstream fstream_in;
    fstream_in.open(g_strNameFile);
    if (!fstream_in.is_open())
    {
        std::cout << "Không có dữ liệu !" << std::endl;
        return;
    }

    while (!fstream_in.eof())
    {
        std::string data;
        std::getline(fstream_in, data);
        if (data.empty())
        {
            continue;
        }
        student* new_student = this->split_data(data, ';');
        std::string rank = new_student->get_rank();
        if (rank == "Vip Pro") {
            this->quantity_vip_pro_rank += 1;
        }
        else if (rank == "Good") {
            this->quantity_good_rank += 1;
        }
        else if (rank == "Normal") {
            this->quantity_normal_rank += 1;
        }
        else if (rank == "Noob") {
            this->quantity_noob_rank += 1;
        }
        else{
            this->quantity_least_rank += 1;
        }
        this->total_student_mark += new_student->get_mark();
        this->size_node += 1;
        this->new_student(new_student);
    }
    fstream_in.close();
}

void student_service::backup_data()
{
    std::ofstream fstream_out;
    fstream_out.open(g_strNameFile);
    if (!fstream_out.is_open())
    {
        std::cout << "Đã có lỗi xảy ra !" << std::endl;
        return;
    }

    node_student* node_head = this->node_head;

    if (node_head == NULL)
    {
        return;
    }

    while (node_head != NULL)
    {
        student* new_student = node_head->data;
        fstream_out << new_student->in_line_data() << std::endl;
        node_head = node_head->next;
    }
}

void student_service::add_student()
{

    std::cin.ignore();

    std::ofstream fstream_out;
    fstream_out.open(g_strNameFile, std::ios::ate | std::ios::app);

    std::string name = "";
    int age = 0;
    float mark = 0;
    std::cout << "Nhập tên sinh viên :";
    std::getline(std::cin, name);
    std::cout << "Nhập tuổi sinh viên :";
    std::cin >> age;
    std::cout << "Nhập điểm sinh viên :";
    std::cin >> std::fixed >> std::setprecision(1) >> mark;
    student* new_student = new student(name, age, mark);

    if (!fstream_out.is_open())
    {
        std::cout << "Thêm lỗi !" << std::endl;
        return;
    }
    fstream_out << new_student->in_line_data() << std::endl;
    this->new_student(new_student);
    std::cin.ignore();
    this->nextOrther();
    fstream_out.close();
}

void student_service::read_student()
{
    node_student* node_head = this->node_head;

    if (node_head == NULL)
    {
        std::cout << "Chưa có sinh viên nào. Hãy thêm sinh viên !" << std::endl;
        std::cin.ignore();
        this->nextOrther();
        return;
    }

    int max_size_name = node_head->data->get_name().size();

    while (node_head != NULL)
    {
        std::string name = node_head->data->get_name();

        if (node_head->next != NULL)
        {
            std::string name_next = node_head->next->data->get_name();
            if (name.size() <= name_next.size())
            {
                max_size_name = name_next.size();
            }
        }
        node_head = node_head->next;
    }

    int index = 1;
    int size_setw_name = max_size_name + 3;
    int size_setw_age = 10;
    int size_setw_mark = 10;
    int size_setw_rank = 15;
    int sum_size_setw = size_setw_name + size_setw_age + size_setw_mark + size_setw_rank + 22;
    std::cout << "DANH SÁCH SINH VIÊN :" << std::endl;
    std::cout << "+";
    for (int i = 0; i <= sum_size_setw; i++)
    {
        std::cout << "-";
    }
    std::cout << "+" << std::endl;
    std::cout << "|" << "STT" << std::setw(5) << "|" << "ID" << std::setw(13) << "|" << "Tên" << std::setw(max_size_name) << "|" << "Tuổi" << std::setw(6) << "|" << "Điểm" << std::setw(6) << "|" << "Xếp loại" << std::setw(8) << "|" << std::endl;
    std::cout << "+";
    for (int i = 0; i <= sum_size_setw; i++)
    {
        std::cout << "-";
    }
    std::cout << "+" << std::endl;

    node_student* node_main = this->node_head;

    while (node_main != NULL)
    {
        int id = node_main->data->get_id();
        std::string name = node_main->data->get_name();
        int age = node_main->data->get_age();
        float mark = (std::round(node_main->data->get_mark() * 100)) / 100;
        std::string rank = node_main->data->get_rank();

        int size_setw_item_index = 8 - std::to_string(index).size();
        int size_setw_item_id = 15 - std::to_string(id).size();
        int size_setw_item_name = size_setw_name - name.size();
        int size_setw_item_age = size_setw_age - std::to_string(age).size();
        int size_setw_item_mark = size_setw_mark - (mark >= 10 ? 4 : 3);
        int size_setw_item_rank = size_setw_rank - rank.size() + 1;

        std::cout << "|" << index << std::setw(size_setw_item_index) << "|";
        std::cout << id << std::setw(size_setw_item_id) << "|";
        std::cout << name << std::setw(size_setw_item_name) << "|";
        std::cout << age << std::setw(size_setw_item_age) << "|";
        std::cout << std::fixed << std::setprecision(1) << mark << std::setw(size_setw_item_mark) << "|";
        std::cout << rank << std::setw(size_setw_item_rank) << "|";
        std::cout << std::endl;
        std::cout << "+";
        for (int i = 0; i <= sum_size_setw; i++)
        {
            std::cout << "-";
        }
        std::cout << "+" << std::endl;
        node_main = node_main->next;
        index++;
    }
    std::cin.ignore();
    this->nextOrther();
}

void student_service::remove_student()
{
    int id = 0;
    std::cout << "Nhập Id sinh viên cần xóa :";
    std::cin >> id;
    node_student* node_head = this->node_head;
    node_student* node_temp = this->node_head;
    node_student* node_before = NULL;
    node_student* node_student = NULL;

    if (node_head == NULL)
    {
        std::cout << "Chưa có sinh viên nào. Hãy thêm sinh viên !" << std::endl;
        this->nextOrther();
        return;
    }

    if (id == node_head->data->get_id())
    {
        node_student = node_head;
        node_temp = node_student->next;
        this->node_head = node_temp;
        std::cout << "Xóa thành công !" << std::endl;
        this->backup_data();
        this->nextOrther();
        delete node_student;
        return;
    }

    while (node_head != NULL)
    {
        if (node_head->next != NULL)
        {
            if (id == node_head->next->data->get_id())
            {
                node_before = node_head;
                node_student = node_head->next;
                break;
            }
        }
        node_head = node_head->next;
    }

    if (node_student == NULL)
    {
        std::cout << "Không tìm thấy sinh viên này !" << std::endl;
        this->nextOrther();
        return;
    }

    node_before->next = node_student->next;
    std::cout << "Xóa thành công !" << std::endl;
    this->backup_data();
    std::cin.ignore();
    this->nextOrther();
    delete node_student;
}

void student_service::update_student()
{
    int id = 0;
    std::cout << "Nhập Id sinh viên cần sửa :";
    std::cin >> id;

    node_student* node_head = this->node_head;
    node_student* node_temp = this->node_head;
    node_student* node_student = NULL;

    if (node_head == NULL)
    {
        std::cout << "Chưa có sinh viên nào. Hãy thêm sinh viên !" << std::endl;
        this->nextOrther();
        return;
    }

    if (id == node_head->data->get_id())
    {
        node_student = node_head;
    }
    else {
        while (node_temp != NULL)
        {
            if (node_temp->data->get_id() == id) {
                node_student = node_temp;
                break;
            }
            node_temp = node_temp->next;
        }
    }

    if (node_student != NULL) {

        std::cout << "Đã tìm thấy sinh viên có mã : " << id << " !" << std::endl;
        std::cout << "Thông tin sinh viên :" << std::endl;
        int size_setw_name = node_student->data->get_name().size();
        int size_setw_age = 10;
        int size_setw_mark = 10;
        int size_setw_rank = 15;
        int sum_size_setw = size_setw_name + size_setw_age + size_setw_mark + size_setw_rank + 17;

        std::cout << "+";
        for (int i = 0; i <= sum_size_setw; i++)
        {
            std::cout << "-";
        }
        std::cout << "+" << std::endl;
        std::cout << "|" << "ID" << std::setw(13) << "|" << "Tên" << std::setw(size_setw_name) << "|" << "Tuổi" << std::setw(6) << "|" << "Điểm" << std::setw(6) << "|" << "Xếp loại" << std::setw(8) << "|" << std::endl;
        std::cout << "+";
        for (int i = 0; i <= sum_size_setw; i++)
        {
            std::cout << "-";
        }

        std::cout << "+" << std::endl;
        int id = node_student->data->get_id();
        std::string name = node_student->data->get_name();
        int age = node_student->data->get_age();
        float mark = (std::round(node_student->data->get_mark() * 100)) / 100;
        std::string rank = node_student->data->get_rank();

        int size_setw_item_id = 15 - std::to_string(id).size();
        int size_setw_item_name = (size_setw_name + 3) - name.size();
        int size_setw_item_age = size_setw_age - std::to_string(age).size();
        int size_setw_item_mark = size_setw_mark - (mark >= 10 ? 4 : 3);
        int size_setw_item_rank = size_setw_rank - rank.size() + 1;
        std::cout << "|";
        std::cout << id << std::setw(size_setw_item_id) << "|";
        std::cout << name << std::setw(size_setw_item_name) << "|";
        std::cout << age << std::setw(size_setw_item_age) << "|";
        std::cout << std::fixed << std::setprecision(1) << mark << std::setw(size_setw_item_mark) << "|";
        std::cout << rank << std::setw(size_setw_item_rank) << "|";
        std::cout << std::endl;
        std::cout << "+";
        for (int i = 0; i <= sum_size_setw; i++)
        {
            std::cout << "-";
        }
        std::cout << "+" << std::endl;

        std::string new_name = "";
        std::string new_age = "";
        std::string new_mark = "";
        std::cin.ignore();
        std::cout << "Sửa tên sinh viên ( Enter để bỏ qua ) :";
        std::getline(std::cin, new_name);
        std::cout << "Sửa tuổi sinh viên ( Enter để bỏ qua ) :";
        std::getline(std::cin, new_age);
        std::cout << "Sửa điểm sinh viên ( Enter để bỏ qua ) :";
        std::getline(std::cin, new_mark);

        if (new_name != "") {
            node_student->data->set_name(new_name);
        }

        if (new_age != "") {
            int new_age_value = std::stod(new_age);
            node_student->data->set_age(new_age_value);
        }

        if (new_mark != "") {
            float new_mark_value = std::stod(new_mark);
            node_student->data->set_mark(new_mark_value);
        }
        std::cout << "Đã sửa thành công !";
        this->backup_data();
        this->nextOrther();
    }
    else {
        std::cout << "Không tìm thấy sinh viên nào có mã : " << id << " !" << std::endl;
        this->nextOrther();
    }

}

void student_service::search_student() {
    std::cin.ignore();
    node_student* node_head = this->node_head;

    if (node_head == NULL)
    {
        std::cout << "Chưa có sinh viên nào. Hãy thêm sinh viên !" << std::endl;
        std::cin.ignore();
        this->nextOrther();
        return;
    }

    std::string text_search = "";
    std::cout << "Nhập tên sinh viên cần tìm :";
    std::getline(std::cin, text_search);

    int max_size_name = node_head->data->get_name().size();

    while (node_head != NULL)
    {
        std::string name = node_head->data->get_name();

        if (node_head->next != NULL)
        {
            std::string name_next = node_head->next->data->get_name();
            if (name.size() <= name_next.size())
            {
                max_size_name = name_next.size();
            }
        }
        node_head = node_head->next;
    }

    int index = 1;
    int size_setw_name = max_size_name + 3;
    int size_setw_age = 10;
    int size_setw_mark = 10;
    int size_setw_rank = 15;
    int sum_size_setw = size_setw_name + size_setw_age + size_setw_mark + size_setw_rank + 22;
    std::cout << "DANH SÁCH SINH VIÊN :" << std::endl;
    std::cout << "+";
    for (int i = 0; i <= sum_size_setw; i++)
    {
        std::cout << "-";
    }
    std::cout << "+" << std::endl;
    std::cout << "|" << "STT" << std::setw(5) << "|" << "ID" << std::setw(13) << "|" << "Tên" << std::setw(max_size_name) << "|" << "Tuổi" << std::setw(6) << "|" << "Điểm" << std::setw(6) << "|" << "Xếp loại" << std::setw(8) << "|" << std::endl;
    std::cout << "+";
    for (int i = 0; i <= sum_size_setw; i++)
    {
        std::cout << "-";
    }
    std::cout << "+" << std::endl;

    node_student* node_main = this->node_head;

    while (node_main != NULL)
    {

        int id = node_main->data->get_id();
        std::string name = node_main->data->get_name();
        int age = node_main->data->get_age();
        float mark = (std::round(node_main->data->get_mark() * 100)) / 100;
        std::string rank = node_main->data->get_rank();

        size_t index_text_search = name.find(text_search);

        if (index_text_search != std::string::npos) {
            int size_setw_item_index = 8 - std::to_string(index).size();
            int size_setw_item_id = 15 - std::to_string(id).size();
            int size_setw_item_name = size_setw_name - name.size();
            int size_setw_item_age = size_setw_age - std::to_string(age).size();
            int size_setw_item_mark = size_setw_mark - (mark >= 10 ? 4 : 3);
            int size_setw_item_rank = size_setw_rank - rank.size() + 1;

            std::cout << "|" << index << std::setw(size_setw_item_index) << "|";
            std::cout << id << std::setw(size_setw_item_id) << "|";
            std::cout << name << std::setw(size_setw_item_name) << "|";
            std::cout << age << std::setw(size_setw_item_age) << "|";
            std::cout << std::fixed << std::setprecision(1) << mark << std::setw(size_setw_item_mark) << "|";
            std::cout << rank << std::setw(size_setw_item_rank) << "|";
            std::cout << std::endl;
            std::cout << "+";
            for (int i = 0; i <= sum_size_setw; i++)
            {
                std::cout << "-";
            }
            std::cout << "+" << std::endl;
        }
        node_main = node_main->next;
        index++;
    }
    text_search.erase(std::remove(text_search.begin(), text_search.end(), '\n'), text_search.end());
    this->nextOrther();
}

void student_service::sort(int choie) {
    node_student* node_head = this->node_head;
    node_student* node_next = this->node_head->next;

    if (node_head == NULL)
    {
        std::cout << "Chưa có sinh viên nào. Hãy thêm sinh viên !" << std::endl;
        this->nextOrther();
        return;
    }

    int max_size_name = node_head->data->get_name().size();

    while (node_head != NULL)
    {
        std::string name = node_head->data->get_name();

        while (node_next != NULL)
        {
            if (node_head->next != NULL)
            {
                std::string name_next = node_head->next->data->get_name();
                if (name.size() <= name_next.size())
                {
                    max_size_name = name_next.size();
                }

                if (choie == 1) {
                    if (node_head->data->get_name()[0] >= node_next->data->get_name()[0]) {
                        student* temp_student = node_head->data;
                        node_head->data = node_next->data;
                        node_next->data = temp_student;
                    }
                }

                if (choie == 2) {
                    if (node_head->data->get_mark() <= node_next->data->get_mark()) {
                        student* temp_student = node_head->data;
                        node_head->data = node_next->data;
                        node_next->data = temp_student;
                    }
                }

                if (choie == 3) {
                    if (node_head->data->get_age() <= node_next->data->get_age()) {
                        student* temp_student = node_head->data;
                        node_head->data = node_next->data;
                        node_next->data = temp_student;
                    }
                }
            }
            node_next = node_next->next;
        }

        node_head = node_head->next;
        if (node_head != NULL) {
            node_next = node_head->next;
        }
    }

    int index = 1;
    int size_setw_name = max_size_name + 3;
    int size_setw_age = 10;
    int size_setw_mark = 10;
    int size_setw_rank = 15;
    int sum_size_setw = size_setw_name + size_setw_age + size_setw_mark + size_setw_rank + 22;
    std::cout << "DANH SÁCH SINH VIÊN THEO " << (choie == 1 ? "TÊN" : choie == 2 ? "ĐIỂM" : "TUỔI") << std::endl;
    std::cout << "+";
    for (int i = 0; i <= sum_size_setw; i++)
    {
        std::cout << "-";
    }
    std::cout << "+" << std::endl;
    std::cout << "|" << "STT" << std::setw(5) << "|" << "ID" << std::setw(13) << "|" << "Tên" << std::setw(max_size_name) << "|" << "Tuổi" << std::setw(6) << "|" << "Điểm" << std::setw(6) << "|" << "Xếp loại" << std::setw(8) << "|" << std::endl;
    std::cout << "+";
    for (int i = 0; i <= sum_size_setw; i++)
    {
        std::cout << "-";
    }
    std::cout << "+" << std::endl;

    node_student* node_main = this->node_head;

    while (node_main != NULL)
    {
        int id = node_main->data->get_id();
        std::string name = node_main->data->get_name();
        int age = node_main->data->get_age();
        float mark = (std::round(node_main->data->get_mark() * 100)) / 100;
        std::string rank = node_main->data->get_rank();

        int size_setw_item_index = 8 - std::to_string(index).size();
        int size_setw_item_id = 15 - std::to_string(id).size();
        int size_setw_item_name = size_setw_name - name.size();
        int size_setw_item_age = size_setw_age - std::to_string(age).size();
        int size_setw_item_mark = size_setw_mark - (mark >= 10 ? 4 : 3);
        int size_setw_item_rank = size_setw_rank - rank.size() + 1;

        std::cout << "|" << index << std::setw(size_setw_item_index) << "|";
        std::cout << id << std::setw(size_setw_item_id) << "|";
        std::cout << name << std::setw(size_setw_item_name) << "|";
        std::cout << age << std::setw(size_setw_item_age) << "|";
        std::cout << std::fixed << std::setprecision(1) << mark << std::setw(size_setw_item_mark) << "|";
        std::cout << rank << std::setw(size_setw_item_rank) << "|";
        std::cout << std::endl;
        std::cout << "+";
        for (int i = 0; i <= sum_size_setw; i++)
        {
            std::cout << "-";
        }
        std::cout << "+" << std::endl;
        node_main = node_main->next;
        index++;
    }
}

void student_service::sort_student() {
    int choie = 0;
    do
    {
        std::cout << "\nSẮP XẾP THEO :" << std::endl;
        std::cout << "***************************************" << std::endl;
        std::cout << "* 1.Sắp xếp theo tên                  *" << std::endl;
        std::cout << "* 2.Sắp xếp theo điểm                 *" << std::endl;
        std::cout << "* 3.Sắp xếp theo tuổi                 *" << std::endl;
        std::cout << "* 4.Thoát                             *" << std::endl;
        std::cout << "***************************************" << std::endl;
        std::cout << "Nhập lựa chọn : ";
        std::cin >> choie;
        switch (choie)
        {
        case 1:
            this->sort(choie);
            break;
        case 2:
            this->sort(choie);
            break;
        case 3:
            this->sort(choie);
            break;
        case 4:
            break;
        default:
            break;
        }
    } while (choie != 4);
    this->nextOrther();
}

void student_service::statistical() {
    std::cin.ignore();
    float average_score = (float)(std::round((this->total_student_mark / this->size_node) * 100)) / 100;

    float ratio_vip_pro = (float) this->quantity_vip_pro_rank / this->size_node;
    float ratio_good = (float)this->quantity_good_rank / this->size_node;
    float ratio_normal = (float)this->quantity_normal_rank / this->size_node;
    float ratio_noob = (float)this->quantity_noob_rank / this->size_node;
    float ratio_least = (float)this->quantity_least_rank / this->size_node;

    float ratio_vip_pro_rank = ratio_vip_pro * 100;
    float ratio_good_rank = ratio_good * 100;
    float ratio_normal_rank = ratio_normal * 100;
    float ratio_noob_rank = ratio_noob * 100;
    float ratio_least_rank = ratio_least * 100;

    std::cout << "\nSỐ LƯỢNG THỐNG KÊ\n" << std::endl;
    std::cout << "Số học sinh xuất sắc : " << this->quantity_vip_pro_rank << std::endl;
    std::cout << "Số học sinh giỏi : " << this->quantity_good_rank << std::endl;
    std::cout << "Số học sinh khá : " << this->quantity_normal_rank << std::endl;
    std::cout << "Số học sinh trung bình : " << this->quantity_noob_rank << std::endl;
    std::cout << "Số học sinh kém : " << this->quantity_least_rank << std::endl;
    std::cout << "Điểm trung bình của lớp : " << average_score << std::endl;
    std::cout << "Tỉ lệ học sinh xuất sắc : " << ratio_vip_pro_rank << " %" << std::endl;
    std::cout << "Tỉ lệ học sinh giỏi : " << ratio_good_rank << " %" << std::endl;
    std::cout << "Tỉ lệ học sinh khá : " << ratio_normal_rank << " %" << std::endl;
    std::cout << "Tỉ lệ học sinh trung bình : " << ratio_noob_rank << " %" << std::endl;
    std::cout << "Tỉ lệ học sinh kém : " << ratio_least_rank << " %" << std::endl;

    this->nextOrther();
}

void student_service::nextOrther()
{
    std::string s;
    std::cout << "\nẤn Enter để tiếp tục ...";
    std::getline(std::cin, s);
    system("cls");
}

void student_service::menu()
{
    int choie = 0;
    do
    {
        std::cout << "QUẢN LÝ SINH VIÊN" << std::endl;
        std::cout << "***************************************" << std::endl;
        std::cout << "* 1.Danh sách sinh viên               *" << std::endl;
        std::cout << "* 2.Thêm sinh viên                    *" << std::endl;
        std::cout << "* 3.Xóa sinh viên                     *" << std::endl;
        std::cout << "* 4.Sửa sinh viên                     *" << std::endl;
        std::cout << "* 5.Tìm kiếm sinh viên                *" << std::endl;
        std::cout << "* 6.Sắp xếp sinh viên                 *" << std::endl;
        std::cout << "* 7.Thống kê                          *" << std::endl;
        std::cout << "* 8.Thoát                             *" << std::endl;
        std::cout << "***************************************" << std::endl;
        std::cout << "Nhập lựa chọn : ";
        try {
            std::cin >> choie;
            if (std::cin.fail()) {
                std::cin.clear();
                std::cin.ignore(9999, '\n');
                this->nextOrther();
            }else {
                switch (choie)
                {
                case 1:
                    this->read_student();
                    break;
                case 2:
                    this->add_student();
                    break;
                case 3:
                    this->remove_student();
                    break;
                case 4:
                    this->update_student();
                    break;
                case 5:
                    this->search_student();
                    break;
                case 6:
                    this->sort_student();
                    break;
                case 7:
                    this->statistical();
                    break;
                default:
                    break;
                }
            }
        }
        catch (std::exception e) {

        }
    } while (choie != 8);
}

int main(int argv, char** argc)
{
    student_service* service = new student_service();
    service->load_data();
    service->menu();
    delete service;
    return 0;
}