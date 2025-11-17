#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FUNCIONARIOS 200
#define MAX_HORAS_EXTRAS 50
#define ARQUIVO_DADOS "funcionarios.dat"

typedef struct{
  int tipoDia; // 1 = dia de semana, 2 = fim de semana/feriado
  int horas;
  float valorPago;
}RegistroHoraExtra;

typedef struct{
  char nome[100], cargo[30];
  int idade;
  float salario;
  int diasSemana, horasDias;
  RegistroHoraExtra horasExtras[MAX_HORAS_EXTRAS];
  int totalHorasExtras; // quantidade de registros de horas extras
}Funcionario;

void salvarDados(Funcionario funcionarios[], int total){
  FILE *arquivo = fopen(ARQUIVO_DADOS, "wb");
  if(arquivo == NULL){
    printf("Erro ao salvar dados!\n");
    return;
  }
  
  fwrite(&total, sizeof(int), 1, arquivo);
  fwrite(funcionarios, sizeof(Funcionario), total, arquivo);
  fclose(arquivo);
}

int carregarDados(Funcionario funcionarios[]){
  FILE *arquivo = fopen(ARQUIVO_DADOS, "rb");
  if(arquivo == NULL){
    return 0;
  }
  
  int total;
  size_t lido = fread(&total, sizeof(int), 1, arquivo);
  
  if(lido != 1){
    printf("Erro ao ler dados do arquivo!\n");
    fclose(arquivo);
    return 0;
  }
  
  if(total < 0 || total > MAX_FUNCIONARIOS){
    printf("Arquivo corrompido! Total inválido: %d\n", total);
    fclose(arquivo);
    return 0;
  }
  
  lido = fread(funcionarios, sizeof(Funcionario), total, arquivo);
  fclose(arquivo);
  
  if(lido != (size_t)total){
    printf("Aviso: Arquivo pode estar incompleto. Carregados %zu de %d funcionários.\n", lido, total);
    return (int)lido;
  }
  
  return total;
}

int main(void) {
  Funcionario funcionarios[MAX_FUNCIONARIOS];
  int total = 0;
  int opcao;
  char nomeBusca[100];

  total = carregarDados(funcionarios);
  
  if(total > 0){
    printf("✓ %d funcionário(s) carregado(s) do arquivo!\n\n", total);
  }

  do{
    system("clear");
    printf("----OPÇÕES DE USO----\n");
    printf("1 - CADASTRAR FUNCIONÁRIO\n");
    printf("2 - REMOVER FUNCIONÁRIO\n");
    printf("3 - ESCOLHER FUNCIONÁRIO JÁ CADASTRADO\n");
    printf("4 - LISTAR TODOS FUNCIONÁRIOS\n");
    printf("5 - EDITAR FUNCIONÁRIO\n");
    printf("0 - SAIR\n");
    scanf("%d", &opcao);
    getchar();

    switch (opcao){//cadastrar
      case 1:{
        system("clear");
        if(total >= MAX_FUNCIONARIOS){
          printf("Limite de %d funcionarios atingido\n",MAX_FUNCIONARIOS);
          break;
        }
        else{
          system("clear");
          printf("Digite o nome do funcionário: \n");
          fgets(funcionarios[total].nome, sizeof(funcionarios[total].nome), stdin);
          funcionarios[total].nome[strcspn(funcionarios[total].nome, "\n")] = '\0';

          printf("Digite a idade do funcionario: \n");
          scanf("%d",&funcionarios[total].idade);
          getchar();

          printf("Digite o cargo do funcionário: \n");
          fgets(funcionarios[total].cargo, sizeof(funcionarios[total].cargo), stdin);
          funcionarios[total].cargo[strcspn(funcionarios[total].cargo, "\n")] = '\0';

          printf("Digite o salario do funcionário: \n");
          scanf("%f", &funcionarios[total].salario);

          printf("Digite quantos dias o funcionário trabalha na semana: \n");
          scanf("%d",&funcionarios[total].diasSemana);

          printf("Digite quantas horas o funcionario trabalha por dia: \n");
          scanf("%d",&funcionarios[total].horasDias);
          getchar();

          funcionarios[total].totalHorasExtras = 0; // inicializa o contador

          total ++;
          salvarDados(funcionarios, total);
          system("clear");
          printf("FUNCIONÁRIO CADASTRADO!!\n");
          printf("\n");
          break;        
        }
      }
      case 2:{//remover
        if (total == 0){
          system("clear");
          printf("NENHUM FUNCIONÁRIO CADASTRADO\n");
          break;
        }
        else{
          system("clear");
          printf("Digite o nome do funcionário que será removido: \n");
          fgets(nomeBusca, sizeof(nomeBusca), stdin);
          nomeBusca[strcspn(nomeBusca, "\n")] = '\0';

          int encontrado = 0;
          for (int i = 0; i < total;i++){
              if (strcmp(funcionarios[i].nome, nomeBusca) == 0) {
                for (int j = i; j < total - 1; j++) {
                    funcionarios[j] = funcionarios[j + 1];
                }
                total --;
                salvarDados(funcionarios, total);
                encontrado = 1;
                printf("Funcionártio %s removido com sucesso\n",nomeBusca);
                break;
              }
            }
            if(!encontrado){
              printf("Funcionário %s não encontrado\n",nomeBusca);
            }

        }
        break;
      }
      case 3:{//escolher funcionário
        system("clear");
        printf("Digite o nome do funcionário: \n");
        fgets(nomeBusca, sizeof(nomeBusca), stdin);
        nomeBusca[strcspn(nomeBusca, "\n")] = '\0';

        int encontrado = 0;
        for (int i = 0; i < total; i++){
          if(strcmp(funcionarios[i].nome, nomeBusca) == 0){
            encontrado = 1;
            int opcaoFunc;

            do{
              system("clear");
              printf("----FUNCIONÁRIO: %s----\n", funcionarios[i].nome);
              printf("\nO que você deseja fazer?\n");
              printf("1 - Funcionário vai fazer HORA EXTRA\n");
              printf("2 - Apenas VER DADOS do funcionário\n");
              printf("0 - Voltar ao Menu Principal\n");
              printf("\nDigite a opção: ");
              scanf("%d", &opcaoFunc);
              getchar();

              switch(opcaoFunc){
                case 1:{ // Registrar horas extras
                  if(funcionarios[i].totalHorasExtras >= MAX_HORAS_EXTRAS){
                    printf("Limite de registros de horas extras atingido!\n");
                    break;
                  }

                  int tipoDia, horasExtra;
                  printf("\nTipo de dia:\n");
                  printf("1 - Dia de semana\n");
                  printf("2 - Final de semana ou feriado\n");
                  printf("Digite a opção: ");
                  scanf("%d", &tipoDia);

                  if(tipoDia != 1 && tipoDia != 2){
                    printf("Opção inválida!\n");
                    break;
                  }

                  printf("Digite quantas horas extras (1 ou 2): ");
                  scanf("%d", &horasExtra);

                  if(horasExtra != 1 && horasExtra != 2){
                    printf("O funcionário não pode fazer mais de 2h extras por dia!\n");
                    break;
                  }

                  // Calcula o valor da hora extra
                  int horasTotal = (funcionarios[i].horasDias * funcionarios[i].diasSemana) * 4;
                  float salarioHora = funcionarios[i].salario / horasTotal;
                  float valorExtra;

                  if(tipoDia == 1){
                    valorExtra = (salarioHora * horasExtra) * 1.5; // 50% a mais
                  } else {
                    valorExtra = (salarioHora * horasExtra) * 2.0; // 100% a mais
                  }

                  // Salva o registro
                  int idx = funcionarios[i].totalHorasExtras;
                  funcionarios[i].horasExtras[idx].tipoDia = tipoDia;
                  funcionarios[i].horasExtras[idx].horas = horasExtra;
                  funcionarios[i].horasExtras[idx].valorPago = valorExtra;
                  funcionarios[i].totalHorasExtras++;
                  
                  salvarDados(funcionarios, total);

                  system("clear");
                  printf("✓ Horas extras registradas com sucesso!\n\n");
                  printf("----INFORMAÇÕES DO FUNCIONÁRIO----\n");
                  printf("Nome: %s\n", funcionarios[i].nome);
                  printf("Cargo: %s\n", funcionarios[i].cargo);
                  printf("Idade: %d\n", funcionarios[i].idade);
                  printf("Horas Extras: %dh\n", horasExtra);
                  printf("Salário extra: R$ %.2f\n", valorExtra);
                  printf("Salário base: R$ %.2f\n", funcionarios[i].salario);
                  printf("\n");
                  break;
                }

                case 2:{ // Ver dados do funcionário
                  int opcaoVer;
                  do{
                    system("clear");
                    printf("----VER DADOS DO FUNCIONÁRIO: %s----\n", funcionarios[i].nome);
                    printf("\n1 - Ver Informações Completas\n");
                    printf("2 - Ver Histórico de Horas Extras\n");
                    printf("0 - Voltar\n");
                    printf("\nDigite a opção: ");
                    scanf("%d", &opcaoVer);
                    getchar();

                    switch(opcaoVer){
                      case 1:{ // Informações completas
                        system("clear");
                        printf("====================================\n");
                        printf("     DADOS DO FUNCIONÁRIO\n");
                        printf("====================================\n\n");
                        printf("Nome: %s\n", funcionarios[i].nome);
                        printf("Cargo: %s\n", funcionarios[i].cargo);
                        printf("Idade: %d anos\n", funcionarios[i].idade);
                        printf("\n----DADOS CONTRATUAIS----\n");
                        printf("Salário base: R$ %.2f\n", funcionarios[i].salario);
                        printf("Dias de trabalho: %d dias/semana\n", funcionarios[i].diasSemana);
                        printf("Horas por dia: %d horas\n", funcionarios[i].horasDias);

                        printf("\n----RESUMO DE HORAS EXTRAS----\n");
                        if(funcionarios[i].totalHorasExtras == 0){
                          printf("Nenhuma hora extra registrada este mês.\n");
                        } else {
                          int totalHoras = 0;
                          float totalValor = 0;
                          for(int j = 0; j < funcionarios[i].totalHorasExtras; j++){
                            totalHoras += funcionarios[i].horasExtras[j].horas;
                            totalValor += funcionarios[i].horasExtras[j].valorPago;
                          }
                          printf("Registros de horas extras: %d\n", funcionarios[i].totalHorasExtras);
                          printf("Total de horas extras: %dh\n", totalHoras);
                          printf("Total de extras recebido: R$ %.2f\n", totalValor);
                          printf("\n====================================\n");
                          printf("SALÁRIO TOTAL DO MÊS: R$ %.2f\n", funcionarios[i].salario + totalValor);
                          printf("====================================\n");
                        }

                        printf("\nPressione Enter para continuar...");
                        getchar();
                        break;
                      }

                      case 2:{ // Histórico de horas extras
                        system("clear");
                        printf("====================================\n");
                        printf("   HISTÓRICO DE HORAS EXTRAS\n");
                        printf("====================================\n");
                        printf("Funcionário: %s\n\n", funcionarios[i].nome);

                        if(funcionarios[i].totalHorasExtras == 0){
                          printf("Nenhuma hora extra registrada.\n");
                        } else {
                          int totalHoras = 0;
                          float totalValor = 0;

                          for(int j = 0; j < funcionarios[i].totalHorasExtras; j++){
                            printf("Registro %d:\n", j + 1);
                            printf("  Tipo: %s\n", 
                                   funcionarios[i].horasExtras[j].tipoDia == 1 ? "Dia de semana" : "Fim de semana/feriado");
                            printf("  Horas: %dh\n", funcionarios[i].horasExtras[j].horas);
                            printf("  Valor pago: R$ %.2f\n", funcionarios[i].horasExtras[j].valorPago);
                            printf("------------------------------------\n");

                            totalHoras += funcionarios[i].horasExtras[j].horas;
                            totalValor += funcionarios[i].horasExtras[j].valorPago;
                          }

                          printf("\n====================================\n");
                          printf("RESUMO TOTAL\n");
                          printf("====================================\n");
                          printf("Total de horas extras: %dh\n", totalHoras);
                          printf("Total recebido: R$ %.2f\n", totalValor);
                          printf("====================================\n");
                        }
                        printf("\nPressione Enter para continuar...");
                        getchar();
                        break;
                      }

                      case 0:
                        break;

                      default:
                        printf("Opção inválida!\n");
                        printf("\nPressione Enter para continuar...");
                        getchar();
                    }
                  } while(opcaoVer != 0);
                  break;
                }

                case 0:
                  break;

                default:
                  printf("Opção inválida!\n");
              }
            } while(opcaoFunc != 0);

            break;
          }
        }

        if(!encontrado){
          system("clear");
          printf("FUNCIONÁRIO NÃO ENCONTRADO\n");
        }
        break;
      }
      case 4:{//listar todos
        if (total == 0){
          system("clear");
          printf("NENHUM FUNCIONÁRIO CADASTRADO\n");
        }
        else{
          system("clear");
          printf("----LISTA DE FUNCIONÁRIOS----\n");
          for (int i = 0; i < total; i++){
            int totalHoras = 0;
            float totalValorExtras = 0;

            for(int j = 0; j < funcionarios[i].totalHorasExtras; j++){
              totalHoras += funcionarios[i].horasExtras[j].horas;
              totalValorExtras += funcionarios[i].horasExtras[j].valorPago;
            }

            printf("\nFuncionário %d:\n", i + 1);
            printf("Nome: %s\n", funcionarios[i].nome);
            printf("Cargo: %s\n", funcionarios[i].cargo);
            printf("Idade: %d anos\n", funcionarios[i].idade);
            printf("Salário base: R$ %.2f\n", funcionarios[i].salario);
            printf("Registros de horas extras: %d (%dh totais)\n", 
                   funcionarios[i].totalHorasExtras, totalHoras);
            if(totalHoras > 0){
              printf("Total de extras: R$ %.2f\n", totalValorExtras);
              printf("Salário total: R$ %.2f\n", funcionarios[i].salario + totalValorExtras);
            }
          }
        }
        break;
      }
      case 5:{//editar funcionário
        if (total == 0){
          system("clear");
          printf("NENHUM FUNCIONÁRIO CADASTRADO\n");
          break;
        }
        else{
          system("clear");
          printf("Digite o nome do funcionário que será editado: \n");
          fgets(nomeBusca, sizeof(nomeBusca), stdin);
          nomeBusca[strcspn(nomeBusca, "\n")] = '\0';

          int encontrado = 0;
          for (int i = 0; i < total; i++){
            if (strcmp(funcionarios[i].nome, nomeBusca) == 0) {
              encontrado = 1;
              int opcaoEdit;
              
              do{
                system("clear");
                printf("====================================\n");
                printf("  EDITAR FUNCIONÁRIO: %s\n", funcionarios[i].nome);
                printf("====================================\n\n");
                printf("Dados atuais:\n");
                printf("1 - Nome: %s\n", funcionarios[i].nome);
                printf("2 - Cargo: %s\n", funcionarios[i].cargo);
                printf("3 - Idade: %d anos\n", funcionarios[i].idade);
                printf("4 - Salário: R$ %.2f\n", funcionarios[i].salario);
                printf("5 - Dias de trabalho: %d dias/semana\n", funcionarios[i].diasSemana);
                printf("6 - Horas por dia: %d horas\n", funcionarios[i].horasDias);
                printf("0 - Voltar ao Menu Principal\n");
                printf("\nDigite o número do campo que deseja editar: ");
                scanf("%d", &opcaoEdit);
                getchar();

                switch(opcaoEdit){
                  case 1:{
                    printf("\nNome atual: %s\n", funcionarios[i].nome);
                    printf("Digite o novo nome: ");
                    fgets(funcionarios[i].nome, sizeof(funcionarios[i].nome), stdin);
                    funcionarios[i].nome[strcspn(funcionarios[i].nome, "\n")] = '\0';
                    salvarDados(funcionarios, total);
                    printf("\n✓ Nome atualizado com sucesso!\n");
                    printf("\n----DADOS ATUALIZADOS----\n");
                    printf("Nome: %s\n", funcionarios[i].nome);
                    printf("Cargo: %s\n", funcionarios[i].cargo);
                    printf("Idade: %d anos\n", funcionarios[i].idade);
                    printf("Salário: R$ %.2f\n", funcionarios[i].salario);
                    printf("Dias de trabalho: %d dias/semana\n", funcionarios[i].diasSemana);
                    printf("Horas por dia: %d horas\n", funcionarios[i].horasDias);
                    printf("\nPressione Enter para continuar...");
                    getchar();
                    break;
                  }
                  case 2:{
                    printf("\nCargo atual: %s\n", funcionarios[i].cargo);
                    printf("Digite o novo cargo: ");
                    fgets(funcionarios[i].cargo, sizeof(funcionarios[i].cargo), stdin);
                    funcionarios[i].cargo[strcspn(funcionarios[i].cargo, "\n")] = '\0';
                    salvarDados(funcionarios, total);
                    printf("\n✓ Cargo atualizado com sucesso!\n");
                    printf("\n----DADOS ATUALIZADOS----\n");
                    printf("Nome: %s\n", funcionarios[i].nome);
                    printf("Cargo: %s\n", funcionarios[i].cargo);
                    printf("Idade: %d anos\n", funcionarios[i].idade);
                    printf("Salário: R$ %.2f\n", funcionarios[i].salario);
                    printf("Dias de trabalho: %d dias/semana\n", funcionarios[i].diasSemana);
                    printf("Horas por dia: %d horas\n", funcionarios[i].horasDias);
                    printf("\nPressione Enter para continuar...");
                    getchar();
                    break;
                  }
                  case 3:{
                    printf("\nIdade atual: %d anos\n", funcionarios[i].idade);
                    printf("Digite a nova idade: ");
                    scanf("%d", &funcionarios[i].idade);
                    getchar();
                    salvarDados(funcionarios, total);
                    printf("\n✓ Idade atualizada com sucesso!\n");
                    printf("\n----DADOS ATUALIZADOS----\n");
                    printf("Nome: %s\n", funcionarios[i].nome);
                    printf("Cargo: %s\n", funcionarios[i].cargo);
                    printf("Idade: %d anos\n", funcionarios[i].idade);
                    printf("Salário: R$ %.2f\n", funcionarios[i].salario);
                    printf("Dias de trabalho: %d dias/semana\n", funcionarios[i].diasSemana);
                    printf("Horas por dia: %d horas\n", funcionarios[i].horasDias);
                    printf("\nPressione Enter para continuar...");
                    getchar();
                    break;
                  }
                  case 4:{
                    printf("\nSalário atual: R$ %.2f\n", funcionarios[i].salario);
                    printf("Digite o novo salário: ");
                    scanf("%f", &funcionarios[i].salario);
                    getchar();
                    salvarDados(funcionarios, total);
                    printf("\n✓ Salário atualizado com sucesso!\n");
                    printf("\n----DADOS ATUALIZADOS----\n");
                    printf("Nome: %s\n", funcionarios[i].nome);
                    printf("Cargo: %s\n", funcionarios[i].cargo);
                    printf("Idade: %d anos\n", funcionarios[i].idade);
                    printf("Salário: R$ %.2f\n", funcionarios[i].salario);
                    printf("Dias de trabalho: %d dias/semana\n", funcionarios[i].diasSemana);
                    printf("Horas por dia: %d horas\n", funcionarios[i].horasDias);
                    printf("\nPressione Enter para continuar...");
                    getchar();
                    break;
                  }
                  case 5:{
                    printf("\nDias de trabalho atuais: %d dias/semana\n", funcionarios[i].diasSemana);
                    printf("Digite a nova quantidade de dias: ");
                    scanf("%d", &funcionarios[i].diasSemana);
                    getchar();
                    salvarDados(funcionarios, total);
                    printf("\n✓ Dias de trabalho atualizados com sucesso!\n");
                    printf("\n----DADOS ATUALIZADOS----\n");
                    printf("Nome: %s\n", funcionarios[i].nome);
                    printf("Cargo: %s\n", funcionarios[i].cargo);
                    printf("Idade: %d anos\n", funcionarios[i].idade);
                    printf("Salário: R$ %.2f\n", funcionarios[i].salario);
                    printf("Dias de trabalho: %d dias/semana\n", funcionarios[i].diasSemana);
                    printf("Horas por dia: %d horas\n", funcionarios[i].horasDias);
                    printf("\nPressione Enter para continuar...");
                    getchar();
                    break;
                  }
                  case 6:{
                    printf("\nHoras por dia atuais: %d horas\n", funcionarios[i].horasDias);
                    printf("Digite a nova quantidade de horas por dia: ");
                    scanf("%d", &funcionarios[i].horasDias);
                    getchar();
                    salvarDados(funcionarios, total);
                    printf("\n✓ Horas por dia atualizadas com sucesso!\n");
                    printf("\n----DADOS ATUALIZADOS----\n");
                    printf("Nome: %s\n", funcionarios[i].nome);
                    printf("Cargo: %s\n", funcionarios[i].cargo);
                    printf("Idade: %d anos\n", funcionarios[i].idade);
                    printf("Salário: R$ %.2f\n", funcionarios[i].salario);
                    printf("Dias de trabalho: %d dias/semana\n", funcionarios[i].diasSemana);
                    printf("Horas por dia: %d horas\n", funcionarios[i].horasDias);
                    printf("\nPressione Enter para continuar...");
                    getchar();
                    break;
                  }
                  case 0:
                    break;
                  default:
                    printf("Opção inválida!\n");
                    printf("\nPressione Enter para continuar...");
                    getchar();
                }
              } while(opcaoEdit != 0);
              
              break;
            }
          }
          
          if(!encontrado){
            printf("Funcionário %s não encontrado\n", nomeBusca);
          }
        }
        break;
      }
      case 0:
        printf("SAINDO...\n");
        break;
      default:
        printf("OPÇÃO INVÁLIDA\n");
    }
  }while (opcao != 0);
  return 0;
}