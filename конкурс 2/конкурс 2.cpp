#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>                  //указание прототипов
#include <stdlib.h>                 //библиотечных функций 
#include <windows.h>
#include <malloc.h>
#include <string.h>

struct m {
	char name[6][30] = { "Легковой автомобиль", "Грузовик", "Пожарная машина","Самолет",
						 "Вертолет на радиоуправлении", "Конструктор 'Радиолюбитель'" };
	int weight[6] = { 300, 500, 450, 100, 350, 700 };
	int price[6] = { 500, 400, 700, 200, 1200, 1000 };
	int amount[6] = { 5843536, 3983569, 2434427, 8564275, 1768341, 945376 };
}m;
struct d {
	char name[6][30] = { "Кукла", "Игрушечный домик", "Мягкая игрушка",
						 "Набор 'Кухня'", "Детские украшения", "Детская косметика" };
	int weight[6] = { 450, 800, 250, 500, 200, 200 };
	int price[6] = { 300, 1500, 300, 650, 800, 400 };
	int amount[6] = { 8159634, 1759267, 4264527, 2874123, 1689522, 3896345 };
}d;
struct o {
	char name[6][30] = { "Поп ит", "Пластилин", "Слайм",
						 "Набор 'Выращиваем кристаллы'", "Книга", "Фломастеры" };
	int weight[6] = { 50, 100, 50, 200, 200, 100 };
	int price[6] = { 50, 100, 50, 150, 200, 100 };
	int amount[6] = { 4952347, 2589632, 3256876, 1958632, 8589632, 3154973 };
}o;


struct list {
	int i;
	struct list* next; // ссылка на следующий элемент 
};
struct kit {
	int amount;
	int price;
	int weight;
	struct list* head;
	struct list* last;
	struct kit* next; // ссылка на следующий элемент 
};
struct kit* head_k = NULL, * last_k = NULL, * girl_head_k = NULL;

struct genes {
	float inf;
	int number;
	int weight;
	struct genes* next;
};
struct genes* head_g = NULL, * last_g = NULL;

struct genes* get_struct_genes(int nn, int ii) {
	struct genes* p = NULL;
	if ((p = (genes*)malloc(sizeof(struct genes))) == NULL) {
		printf("Ошибка при распределении памяти\n");
		exit(1);
	}
	switch (ii) {
	case 0:
		p->inf = float(m.price[nn]) / float(m.weight[nn]);
		p->weight = m.weight[nn];
		break;
	case 1:
		p->inf = float(d.price[nn]) / float(d.weight[nn]);
		p->weight = d.weight[nn];
		break;
	case 2:
		p->inf = float(o.price[nn]) / float(o.weight[nn]);
		p->weight = o.weight[nn];
		break;
	}
	p->number = nn;
	p->next = NULL;
	return p;
}
void spstore_genes(int ii) {
	int t = 0;
	switch (ii) {
	case 0:
		t = sizeof(m.price) / 4;
		break;
	case 1:
		t = sizeof(m.price) / 4;
		break;
	case 2:
		t = sizeof(m.price) / 4;
		break;
	}
	struct genes* p, * f;
	for (int nn = 0; nn < t; nn++) {
		p = get_struct_genes(nn, ii);
		f = NULL;
		if (head_g == NULL && p != NULL) {
			head_g = p;
			last_g = p;
		}
		else if (head_g != NULL && p != NULL) {
			f = head_g;
			if (f->inf < p->inf || (f->inf == p->inf && f->weight <= p->weight)) {
				p->next = head_g;
				head_g = p;
			}
			else {
				if (last_g->inf > p->inf || (last_g->inf == p->inf && last_g->weight >= p->weight)) {
					last_g->next = p;
					last_g = p;
				}
				else {
					while (f->next->inf > p->inf || (f->next->inf == p->inf && f->next->weight >= p->weight)) {
						f = f->next;
					}
					p->next = f->next;
					f->next = p;
				}
			}
		}
	}
}
void del_genes(int t) {
	struct genes* struc = head_g; // указатель, проходящий по списку установлен на начало списка
	struct genes* prev = NULL;// указатель на предшествующий удаляемому элемент
	struct genes* p = NULL;
	if (head_g == NULL) { // если голова списка равна NULL, то список пуст
		return;
	}
	if (t == struc->number) { // если удаляемый элемент - первый
		head_g = struc->next; // установливаем голову на следующий элемент
		free(struc);  // удаляем первый элемент
		struc = head_g; // устанавливаем указатель для продолжения поиска
	}
	else {
		prev = struc;
		struc = struc->next;
	}
	while (struc) { // проход по списку и поиск удаляемого элемента
		if (t == struc->number) { // если нашли, то
			if (struc->next) {  // если найденный элемент не последний в списке
				prev->next = struc->next; // меняем указатели
				free(struc);            // удаляем  элемент
				struc = prev->next; // устанавливаем указатель для продолжения поиска
			}
			else {            // если найденный элемент последний в списке
				prev->next = NULL; // обнуляем указатель предшествующего элемента
				free(struc);    // удаляем  элемент
				break;
			}
		}
		else { // если не нашли, то
			prev = struc; // устанавливаем указатели для продолжения поиска
			struc = struc->next;
		}
	}
	struc = head_g;
}
void print(void) {
	struct genes* struc = head_g;
	if (head_g != NULL) {
		while (struc) {
			printf("%f: %3d  %3d\n", struc->inf, struc->number, struc->weight);
			struc = struc->next;
		}
	}
	else {
		printf("genes пуст");
	}
	return;
}

void add_kit() {
	struct kit* p = NULL;
	if ((p = (kit*)malloc(sizeof(struct kit))) == NULL)  // выделяем память под новый элемент списка
	{
		printf("Ошибка при распределении памяти\n");
		exit(1);
	}
	p->head = NULL;
	p->last = NULL;
	p->next = NULL;
	if (head_k == NULL) {
		head_k = p;
		last_k = p;
	}else {
		last_k->next = p;
		last_k = p;
	}
}
void add_list(int i, struct kit* struc1) {
	struct list* p = NULL, * f = NULL;
	if ((p = (list*)malloc(sizeof(struct list))) == NULL)
	{
		printf("Ошибка при распределении памяти\n");
		exit(1);
	}
	p->i = i;
	p->next = NULL;
	if (p != NULL) {
		if (struc1->head == NULL) {
			struc1->head = p;
			struc1->last = p;
		}
		else {
			struc1->last->next = p;
			struc1->last = p;
		}
	}
}
void review(struct list* struc) {
	if (struc != NULL) {
		while (struc) {
			printf("%d", struc->i);
			struc = struc->next;
			if (struc) printf(",  ");
		}
	}
}
void review_kit() {
	struct kit* struc = head_k;
	while (struc) {
		printf("%10d %10d %10d ", struc->amount, struc->price, struc->weight);
		review(struc->head);
		printf("\n");
		struc = struc->next;
	}
}

int nab_genes_m(int ml, int mas) {
	struct genes* p;
	struct list* pp;
	int gram, min_amount, price;
	while (ml > 0 && head_g) {
		add_kit();
		p = head_g;
		gram = m.weight[p->number];
		min_amount = m.amount[p->number];
		price = m.price[p->number];
		add_list(p->number + 1, last_k);
		p = p->next;
		while (p) {
			if (m.weight[p->number] + gram <= mas) {
				gram += m.weight[p->number];
				price += m.price[p->number];
				add_list(p->number + 1, last_k);
				if (min_amount > m.amount[p->number]) {
					min_amount = m.amount[p->number];
				}
			}
			p = p->next;
		}
		if (min_amount > ml)
			min_amount = ml;
		ml -= min_amount;
		last_k->price = price;
		last_k->amount = min_amount;
		last_k->weight = gram;

		pp = last_k->head;
		while (pp) {
			m.amount[pp->i - 1] -= min_amount;
			if (m.amount[pp->i - 1] == 0) 
				del_genes(pp->i - 1);
			pp = pp->next;
		}
		
	}
	return ml;
}
int nab_genes_g(int ml, int mas) {
	struct genes* p;
	struct list* pp;
	int gram, min_amount, price;
	while (ml > 0 && head_g) {
		add_kit();
		struct genes* p = head_g;
		gram = d.weight[p->number];
		min_amount = d.amount[p->number];
		price = d.price[p->number];
		add_list(p->number + 1, last_k);
		p = p->next;
		while (p) {
			if (d.weight[p->number] + gram <= mas) {
				gram += d.weight[p->number];
				price += d.price[p->number];
				add_list(p->number + 1, last_k);
				if (min_amount > d.amount[p->number]) {
					min_amount = d.amount[p->number];
				}
			}
			p = p->next;
		}
		if (min_amount > ml)
			min_amount = ml;
		ml -= min_amount;
		last_k->price = price;
		last_k->amount = min_amount;
		last_k->weight = gram;

		pp = last_k->head;
		while (pp) {
			d.amount[pp->i - 1] -= min_amount;
			if (d.amount[pp->i - 1] == 0)
				del_genes(pp->i - 1);
			pp = pp->next;
		}
		
	}
	return ml;
}

int rasp_genes_m(int male) {
	struct kit* k = head_k;
	struct list* l;
	int t = -1;
	while (k && male != 0) {
		while (k && k->head == k->last)
			k = k->next;
		
		if (k == NULL) 
			return male; 
		l = k->head;
		t = l->i - 1;
		if (k->amount < male) {
			k->price -= m.price[t];
			k->weight -= m.weight[t];
			add_kit();
			last_k->amount = k->amount;
			last_k->price = m.price[t];
			last_k->weight = m.weight[t];
			add_list(t + 1, last_k);
			k->head = l->next;
			free(l);
			male -= k->amount;
		}
		else if (k->amount > male) {
			k->amount -= male;
			add_kit();
			last_k->amount = male;
			last_k->price = k->price - m.price[t];
			last_k->weight = k->weight - m.weight[t];
			l = k->head->next;
			while (l) {
				add_list(l->i, last_k);
				l = l->next;
			}
			add_kit();
			last_k->amount = male;
			last_k->price = m.price[t];
			last_k->weight = m.weight[t];
			add_list(t + 1, last_k);
			male = 0;
		}	
	}
	return 0;
}
int rasp_genes_g(int male) {
	struct kit* k = girl_head_k->next;
	struct list* l;
	int t = -1;
	while (male != 0) {
		while (k && k->head == k->last)
			k = k->next;

		if (k == NULL)
			return male;
		l = k->head;
		t = l->i - 1;
		if (k->amount < male) {
			k->price -= d.price[t];
			k->weight -= d.weight[t];
			add_kit();
			last_k->amount = k->amount;
			last_k->price = d.price[t];
			last_k->weight = d.weight[t];
			add_list(t + 1, last_k);
			k->head = l->next;
			free(l);
			male -= k->amount;
		}
		else if (k->amount > male) {
			k->amount -= male;
			add_kit();
			last_k->amount = male;
			last_k->price = k->price - d.price[t];
			last_k->weight = k->weight - d.weight[t];
			l = k->head->next;
			while (l) {
				add_list(l->i, last_k);
				l = l->next;
			}
			add_kit();
			last_k->amount = male;
			last_k->price = d.price[t];
			last_k->weight = d.weight[t];
			add_list(t + 1, last_k);
			male = 0;
		}

	}
	return 0;
}

void dub_genes_m(int mas) {
	struct kit* k = head_k;
	struct genes* p = head_g;
	struct list* l = NULL;
	int gram, min_amount, price, y;
	while (k) {
		p = head_g;
		gram = 0, y = 0, price = 0, min_amount = k->amount;
		while (p) {
			if (k->weight + m.weight[p->number] + gram <= mas) {
				gram += m.weight[p->number];
				price += m.price[p->number];
				y = 1;
				if (min_amount > m.amount[p->number])
					min_amount = m.amount[p->number];
			}
			p = p->next;
		}
		if (min_amount < k->amount) {
			add_kit();
			k->amount -= min_amount;
			last_k->amount = min_amount;
			last_k->price = price + k->price;
			last_k->weight = gram + k->weight;
			l = k->head;
			while (l) {
				add_list(l->i, last_k);
				l = l->next;
			}
			l = last_k->head;
		}
		p = head_g;
		gram = 0;
		while (p) {
			if (k->weight + m.weight[p->number] + gram <= mas) {
				gram += m.weight[p->number];
				if (min_amount < k->amount) {
					add_list(p->number + 1, last_k);
				}
				else {
					add_list(p->number + 1, k);
				}
			}
			p = p->next;
		}
		if (min_amount == k->amount) {
			k->price += price;
			k->weight += gram;
			l = k->head;
		}
		while (l && y == 1) {
			if (m.amount[l->i - 1] != 0) {
				m.amount[l->i - 1] -= min_amount;
				if (m.amount[l->i - 1] == 0)
					del_genes(l->i - 1);
			}
			l = l->next;
		}
		if (y == 0)
			k = k->next;
	}
}
void dub_genes_g(int mas) {
	struct kit* k = girl_head_k->next;
	struct genes* p = head_g;
	struct list* l = NULL;
	int gram, min_amount, price, y;
	while (k) {
		p = head_g;
		gram = 0, y = 0, price = 0, min_amount = k->amount;
		while (p) {
			if (k->weight + d.weight[p->number] + gram <= mas) {
				gram += d.weight[p->number];
				price += d.price[p->number];
				y = 1;
				if (min_amount > d.amount[p->number])
					min_amount = d.amount[p->number];
			}
			p = p->next;
		}
		if (min_amount < k->amount) {
			add_kit();
			k->amount -= min_amount;
			last_k->amount = min_amount;
			last_k->price = price + k->price;
			last_k->weight = gram + k->weight;
			l = k->head;
			while (l) {
				add_list(l->i, last_k);
				l = l->next;
			}
			l = last_k->head;
		}
		p = head_g;
		gram = 0;
		while (p) {
			if (k->weight + d.weight[p->number] + gram <= mas) {
				gram += d.weight[p->number];
				if (min_amount < k->amount) {
					add_list(p->number + 1, last_k);
				}
				else {
					add_list(p->number + 1, k);
				}
			}
			p = p->next;
		}
		if (min_amount == k->amount) {
			k->price += price;
			k->weight += gram;
			l = k->head;
		}
		while (l && y == 1) {
			if (d.amount[l->i - 1] != 0){
				d.amount[l->i - 1] -= min_amount;
				if (d.amount[l->i - 1] == 0)
					del_genes(l->i - 1);
			}
			l = l->next;
		}
		if (y == 0)
			k = k->next;
	}
}
void dub_genes_o(int mas) {
	struct kit* k = head_k, *kk = NULL;
	struct genes* p = head_g;
	struct list* l = NULL;
	int gram, min_amount, price, t = 0, y = 0;
	while (k && k->amount) {
		p = head_g;
		gram = 0, price = 0, min_amount = k->amount, y = 0;
		while (p) {
			if (k->weight + o.weight[p->number] + gram <= mas) {
				gram += o.weight[p->number];
				price += o.price[p->number];
				if (min_amount > o.amount[p->number])
					min_amount = o.amount[p->number];
			}
			p = p->next;
		}
		if (gram > 0) {
			if (min_amount < k->amount) {
				y = 1;
				kk = NULL;
				if ((kk = (kit*)malloc(sizeof(struct kit))) == NULL) {
					printf("Ошибка при распределении памяти\n");
					exit(1);
				}
				if (t == 0) {
					kk->next = girl_head_k->next;
					girl_head_k->next = kk;
					girl_head_k = kk;
				}else {
					last_k->next = kk;
					last_k = kk;
				}

				k->amount -= min_amount;
				kk->amount = min_amount;
				kk->price = price + k->price;
				kk->weight = gram + k->weight;
				kk->head = NULL;
				kk->last = NULL;
				l = k->head;
				while (l) {
					add_list(l->i, kk);
					l = l->next;
				}
			}
			p = head_g;
			gram = 0;
			while (p) {
				if (k->weight + o.weight[p->number] + gram <= mas) {
					gram += o.weight[p->number];
					if (y == 1)
						add_list(-p->number - 1, kk);
					else
						add_list(-p->number - 1, k);
					o.amount[p->number] -= min_amount;
				}
				p = p->next;
			}
			if (min_amount == k->amount){	
				k->price += price;
				k->weight += gram;
			}
			for (int nn = 0; nn < sizeof(o.price) / 4; nn++) 
				if (o.amount[nn] == 0)
					del_genes(nn);
		} else {
			k = k->next;
			if (k == girl_head_k->next)
				t = 1;
		}
	}
}
void save(FILE* fps, char* name, int mm) {
	fps = fopen(name, "w");
	fprintf(fps, "Номер, Стоимость, Вес\n");
	struct kit* struc1 = head_k;
	struct list* struc;
	int t = 0;
	while (struc1) {
		for (int i = 0; i < struc1->amount;i++){
			t++;
			fprintf(fps, "%d, %d, %d, ", t, struc1->price, struc1->weight);
			struc = struc1->head;
			while (struc) {
				if (struc->i < 0) {
					fprintf(fps, "%s", o.name[-struc->i-1]);
				}
				else {
					if (t > mm)
						fprintf(fps, "%s", d.name[struc->i - 1]);
					else
						fprintf(fps, "%s", m.name[struc->i - 1]);
				}
				struc = struc->next;
				if (struc)
					fprintf(fps, ", ");
			}
			fprintf(fps, "\n");
		}
		struc1 = struc1->next;
	}
}
void main() {
	SetConsoleCP(1251);
	SetConsoleOutputCP(1251);
	FILE* fps;
	char name[] = "C:/Users/snachi/Desktop/конкурс 2/gift_list.txt";
	char* n = name;
	int mas = 1000;
	int male = 13263223, girl = 12556143;
	int mm = male;
	int ost = 0;
	if ((fps = fopen(name, "r")) != NULL) {
		long long int x = 0, xx = 0, oo = 0, pp = 0;
		for (int i = 0; i < 6; i++) {
			x += long long int(m.amount[i]) * long long int(m.price[i]) + long long int(d.amount[i]) * long long int(d.price[i]) + long long int(o.amount[i]) * long long int(o.price[i]);
			xx += long long int(m.amount[i]) * long long int(m.weight[i]) + long long int(d.amount[i]) * long long int(d.weight[i]) + long long int(o.amount[i]) * long long int(o.weight[i]);
		}
		spstore_genes(0);
		print();
		printf("\n");
		rasp_genes_m(nab_genes_m(male, mas));
		dub_genes_m(mas);

		girl_head_k = last_k;

		spstore_genes(1);
		print();
		printf("\n");
		rasp_genes_g(nab_genes_g(girl, mas));
		dub_genes_g(mas);

		spstore_genes(2);
		print();
		printf("\n");
		dub_genes_o(mas);

		printf("количество  стоимость        вес   состав:\n");
		review_kit();

		struct kit* k = head_k;
		while (k) {
			oo += long long int(k->price) * long long int(k->amount);
			pp += long long int(k->weight) * long long int(k->amount);
			k = k->next;
		}
		printf("\nстоимость подарков итого  %lld\nизначально по структурам %lld",oo,x);
		printf("\n\nвес подарков итого       %lld\nизначально по структурам %lld", pp, xx);
		save(fps, name, mm);
	}
}