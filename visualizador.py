import pandas as pd
import plotly.graph_objects as go
from plotly.subplots import make_subplots
import sys
from pathlib import Path
import webbrowser

class VisualizadorOrdenacao:
    CORES = {
        'primary': '#DC2626',
        'secondary': '#F97316',
        'success': '#10B981',
        'info': '#3B82F6',
        'warning': '#FBBF24',
        'dark': '#1F2937',
    }
    
    def __init__(self):
        self.df = None
        self.stats = None
        self.criterio = None
        self.coluna_ordenada = None
        
    def carregar_dados(self, arquivo='dados_ordenados.csv', diretorio=r'C:\Users\dimit\Desktop\Main\output'):
        """Carrega o CSV ordenado"""
        try:
            caminho_completo = Path(diretorio) / arquivo
            
            if not caminho_completo.exists():
                print(f"❌ Arquivo '{caminho_completo}' não encontrado!")
                return False
            
            print(f"📂 Carregando dados ordenados de: {caminho_completo}")
            self.df = pd.read_csv(caminho_completo)
            self.df.columns = self.df.columns.str.strip()
            
            # Limpar strings
            for col in self.df.select_dtypes(include=['object']).columns:
                self.df[col] = self.df[col].str.strip()
            
            print(f"✅ {len(self.df)} registros carregados")
            return True
            
        except Exception as e:
            print(f"❌ Erro ao carregar dados: {e}")
            return False
    
    def carregar_estatisticas(self, arquivo='estatisticas.txt', diretorio=r'C:\Users\dimit\Desktop\Main\output'):
        """Carrega estatísticas do Quick Sort"""
        try:
            caminho_completo = Path(diretorio) / arquivo
            
            if not caminho_completo.exists():
                print(f"❌ Arquivo '{caminho_completo}' não encontrado!")
                return False
            
            print(f"📊 Carregando estatísticas de: {caminho_completo}")
            
            with open(caminho_completo, 'r', encoding='utf-8') as f:
                conteudo = f.read()
            
            self.stats = {
                'criterio': '',
                'total_registros': 0,
                'comparacoes': 0,
                'trocas': 0,
                'tempo_execucao': 0.0
            }
            
            for linha in conteudo.split('\n'):
                if 'Critério:' in linha or 'Critério:' in linha:
                    self.stats['criterio'] = linha.split(':', 1)[1].strip()
                elif 'Total de registros:' in linha:
                    self.stats['total_registros'] = int(linha.split(':')[1].strip())
                elif 'Comparações:' in linha or 'Comparações:' in linha:
                    self.stats['comparacoes'] = int(linha.split(':')[1].strip())
                elif 'Trocas:' in linha:
                    self.stats['trocas'] = int(linha.split(':')[1].strip())
                elif 'Tempo de execução:' in linha or 'Tempo de execução:' in linha:
                    tempo_str = linha.split(':')[1].strip().split()[0]
                    self.stats['tempo_execucao'] = float(tempo_str)
            
            self.criterio = self.stats['criterio']
            
            # Mapear critério para coluna
            mapa_colunas = {
                'ID': 'id_bdq',
                'MUNICÍPIO': 'municipio',
                'MUNICÍPIO': 'municipio',
                'DATA': 'data_pas',
                'BIOMA': 'bioma',
                'LATITUDE': 'lat'
            }
            
            self.coluna_ordenada = mapa_colunas.get(self.criterio, 'id_bdq')
            
            print(f"✅ Estatísticas carregadas")
            print(f"   📋 Critério: {self.criterio}")
            print(f"   📊 Coluna: {self.coluna_ordenada}")
            
            return True
            
        except Exception as e:
            print(f"❌ Erro ao carregar estatísticas: {e}")
            return False
    
    def criar_dashboard(self):
        """Cria dashboard completo"""
        
        print("\n🎨 Gerando dashboard...")
        
        # Criar subplots
        fig = make_subplots(
            rows=3, cols=2,
            row_heights=[0.25, 0.45, 0.30],
            column_widths=[0.5, 0.5],
            subplot_titles=[
                '', '',
                f'📈 Valores Ordenados por {self.criterio}', '',
                '📋 Amostra dos Dados Ordenados', ''
            ],
            specs=[
                [{'type': 'indicator'}, {'type': 'indicator'}],
                [{'type': 'scatter', 'colspan': 2}, None],
                [{'type': 'table', 'colspan': 2}, None]
            ],
            vertical_spacing=0.12
        )
        
        # ROW 1: CARDS DE ESTATÍSTICAS
        
        # Card 1: Comparações
        fig.add_trace(go.Indicator(
            mode="number",
            value=self.stats['comparacoes'],
            title={
                'text': f"🔢 COMPARAÇÕES",
                'font': {'size': 18}
            },
            number={'font': {'size': 50, 'color': self.CORES['primary']}},
        ), row=1, col=1)
        
        # Card 2: Trocas
        fig.add_trace(go.Indicator(
            mode="number",
            value=self.stats['trocas'],
            title={
                'text': f"🔄 TROCAS",
                'font': {'size': 18}
            },
            number={'font': {'size': 50, 'color': self.CORES['info']}},
        ), row=1, col=2)
        
        # ROW 2: GRÁFICO DA COLUNA ORDENADA
        
        coluna = self.coluna_ordenada
        amostra = min(100, len(self.df))
        dados_amostra = self.df.head(amostra)
        
        if coluna in ['id_bdq', 'lat', 'lon']:
            # Linha com área preenchida
            fig.add_trace(go.Scatter(
                x=list(range(1, amostra + 1)),
                y=dados_amostra[coluna],
                mode='lines+markers',
                name='Valores',
                line=dict(color=self.CORES['primary'], width=3),
                marker=dict(size=5, color=self.CORES['secondary']),
                fill='tozeroy',
                fillcolor='rgba(220, 38, 38, 0.2)',
                hovertemplate='<b>Posição:</b> %{x}<br><b>Valor:</b> %{y}<extra></extra>'
            ), row=2, col=1)
            
        else:
            # Barras para categóricos
            contagem = dados_amostra[coluna].value_counts().head(20)
            
            fig.add_trace(go.Bar(
                x=list(range(len(contagem))),
                y=contagem.values,
                text=[f"<b>{idx}</b>" for idx in contagem.index],
                textposition='inside',
                marker=dict(
                    color=contagem.values,
                    colorscale='Reds',
                    showscale=False,
                    line=dict(color=self.CORES['dark'], width=1)
                ),
                hovertemplate='<b>%{text}</b><br>Frequência: %{y}<extra></extra>'
            ), row=2, col=1)
        
        # ROW 3: TABELA DE DADOS
        
        # Usar TODOS os dados
        df_display = self.df
        
        # Destacar coluna ordenada
        colunas_visiveis = ['id_bdq', 'municipio', 'data_pas', 'bioma', 'lat']
        colunas_visiveis = [c for c in colunas_visiveis if c in self.df.columns]
        
        # Garantir que coluna ordenada está visível
        if self.coluna_ordenada not in colunas_visiveis:
            colunas_visiveis.insert(0, self.coluna_ordenada)
        
        # Preparar cores das células
        fill_colors = []
        for col in colunas_visiveis:
            if col == self.coluna_ordenada:
                # Coluna ordenada em destaque
                fill_colors.append(['#FEE2E2'] * len(df_display))
            else:
                fill_colors.append(['white'] * len(df_display))
        
        # Preparar valores
        valores = []
        for col in colunas_visiveis:
            if col in ['lat', 'lon']:
                valores.append([f"{v:.4f}" for v in df_display[col]])
            else:
                valores.append(df_display[col].astype(str).tolist())
        
        # Nomes das colunas com destaque
        nomes_colunas = []
        for col in colunas_visiveis:
            if col == self.coluna_ordenada:
                nomes_colunas.append(f"<b>⭐ {col.upper()}</b>")
            else:
                nomes_colunas.append(col)
        
        fig.add_trace(go.Table(
            header=dict(
                values=nomes_colunas,
                fill_color=self.CORES['primary'],
                font=dict(color='white', size=13, family='Arial Black'),
                align='left',
                height=35
            ),
            cells=dict(
                values=valores,
                fill_color=fill_colors,
                font=dict(size=11),
                align='left',
                height=28
            )
        ), row=3, col=1)
        
        # LAYOUT
        fig.update_layout(
            title={
                'text': (
                    f'<b>RESULTADOS DA ORDENAÇÃO - QUICK SORT</b><br>'
                    f'<sup>Critério: {self.criterio} | '
                    f'{self.stats['total_registros']:,} registros | '
                    f'Tempo: {self.stats['tempo_execucao']:.6f}s | '
                ),
                'x': 0.5,
                'xanchor': 'center',
                'font': {'size': 28, 'color': self.CORES['dark']}
            },
            height=1200,
            showlegend=False,
            paper_bgcolor='#F9FAFB',
            plot_bgcolor='white',
            font=dict(family='Arial', size=12)
        )
        
        # Atualizar eixos do gráfico
        fig.update_xaxes(
            title_text="Posição na sequência ordenada" if coluna in ['id_bdq', 'lat', 'lon'] else "Categorias",
            row=2, col=1,
            showgrid=True,
            gridcolor='rgba(0,0,0,0.1)'
        )
        
        fig.update_yaxes(
            title_text=f"Valor de {coluna}",
            row=2, col=1,
            showgrid=True,
            gridcolor='rgba(0,0,0,0.1)'
        )
        
        return fig
    
    def salvar_e_abrir(self, fig, pasta='visualizacoes'):
        """Salva e abre o dashboard"""
        
        Path(pasta).mkdir(exist_ok=True)
        
        arquivo = Path(pasta) / 'ordenacao_resultados.html'
        
        fig.write_html(
            str(arquivo),
            config={
                'displayModeBar': True,
                'displaylogo': False,
                'toImageButtonOptions': {
                    'format': 'png',
                    'filename': 'ordenacao_quicksort',
                    'height': 1200,
                    'width': 1400,
                    'scale': 2
                }
            }
        )
        
        print(f"\n✅ Dashboard salvo: {arquivo}")
        
        # Abrir no navegador
        try:
            webbrowser.open(str(arquivo.resolve()))
            print("🌐 Dashboard aberto no navegador!")
        except:
            print(f"📂 Abra manualmente: {arquivo}")
        
        return str(arquivo)


def main():
    """Função principal"""
    
    print("="*70)
    print("📊 VISUALIZADOR DE RESULTADOS DA ORDENAÇÃO".center(70))
    print("="*70)
    print()
    
    visualizador = VisualizadorOrdenacao()
    
    # Definir diretório dos arquivos
    diretorio = r'C:\Users\dimit\Desktop\Main\output'
    
    # Carregar dados
    if not visualizador.carregar_dados('dados_ordenados.csv', diretorio):
        print("\n❌ Não foi possível carregar os dados!")
        print("💡 Verifique se o arquivo existe em:")
        print(f"   {diretorio}")
        sys.exit(1)
    
    # Carregar estatísticas
    if not visualizador.carregar_estatisticas('estatisticas.txt', diretorio):
        print("\n❌ Não foi possível carregar as estatísticas!")
        sys.exit(1)
    
    # Criar dashboard
    fig = visualizador.criar_dashboard()
    
    # Salvar e abrir
    visualizador.salvar_e_abrir(fig)
    
    print("\n" + "="*70)
    print("✨ PROCESSO CONCLUÍDO!".center(70))
    print("="*70)


if __name__ == "__main__":
    try:
        main()
    except KeyboardInterrupt:
        print("\n\n⚠️  Interrompido pelo usuário!")
        sys.exit(0)
    except Exception as e:
        print(f"\n❌ Erro: {e}")
        import traceback
        traceback.print_exc()
        sys.exit(1)