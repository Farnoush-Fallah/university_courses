
import requests
import numpy as np
import pandas as pd
import os
from datetime import date, timedelta


def create_url_and_header_historical(date, ticker_code):
    adress = 'https://cdn.tsetmc.com/api/Trade/GetTradeHistory/' + ticker_code +'/' + date + '/false'
    header = {'User-Agent' : 'Mozilla/5.0 (Windows NT 10.0; Win64; x64) AppleWebKit/537.36 (KHTML, like Gecko) Chrome/124.0.0.0 Safari/537.36'}

    return adress , header

def get_the_file_and_status(adress, header):
    raw_file = requests.get(url= adress, headers=header)
    success_txt = '<Response [200]>'
    file = np.array(raw_file.text.split('},{'))
    the_message = str(raw_file)
    if not  the_message == success_txt or len(file) < 10:
        if not the_message == success_txt:
            print(the_message)
        return 1, None
    return 0, file

def create_dataframe_out_of_file(file):
    final_transaction_list = []
    for i in range(len(file)):
        tr_time = int(file[i].split('"hEven":')[1].split(',')[0])
        tr_number = int(file[i].split('"nTran":')[1].split(',')[0])-1
        tr_price = float(file[i].split('"pTran":')[1].split(',')[0])
        tr_volume = int(file[i].split('"qTitTran":')[1].split(',')[0])
        final_transaction_list.append([tr_number, tr_time, tr_price, tr_volume])

    df = pd.DataFrame(final_transaction_list, columns =['number', 'time', 'price', 'volume' ])

    sorted_df = pd.DataFrame(df.sort_values('number').to_numpy(), columns= df.columns, index= df.index)

    return sorted_df

def create_output(final_df, tickers_code_dict, ticker_code, date):

    top_folder_name = 'historical_data_new'
    outname = tickers_code_dict[ticker_code] + '_' + date+'.csv'
    outdir = tickers_code_dict[ticker_code]

    if not os.path.exists(top_folder_name):
        os.mkdir(top_folder_name)

    if not os.path.exists(top_folder_name + '/'+ outdir):
        os.mkdir(top_folder_name + '/'+ outdir)
        
    final_df.to_csv(f"{top_folder_name}/{outdir}/{outname}",index=False)

def get_riz_moamelat_namad_zaman(date, ticker_code, tickers_code_dict):
    
    adress , header = create_url_and_header_historical(date, ticker_code)

    status, file = get_the_file_and_status(adress, header)
    if status !=0:
        return
    
    final_df = create_dataframe_out_of_file(file)
    
    create_output(final_df, tickers_code_dict, ticker_code, date)

def read_tokens_file(path):
    tokens_df = pd.read_excel(path)
    tokens = tokens_df['token'].to_numpy()
    tickers = tokens_df['ticker'].to_numpy()
    the_final_dict ={}
    for i in range(len(tokens)):
        the_final_dict[str(tokens[i])] = tickers[i]

    return the_final_dict

def the_file_already_exsists(ticker, tickers_token_dict, date):
    top_folder_name = 'historical_data'
    outdir = tickers_token_dict[ticker]
    outname = tickers_token_dict[ticker] + '_' + date+'.csv'

    return os.path.isfile( f"{top_folder_name}/{outdir}/{outname}")

def print_summary(current_index, tickers_token_dict, ticker):
    print('- - - - - - - - - - - -  -')
    print(tickers_token_dict[ticker])
    print('done =', current_index, '/', len(tickers_token_dict) )

def get_historical_data(tickers_token_dict, date_list):
    i=0
    for ticker in tickers_token_dict:
        i+=1
        print_summary(i, tickers_token_dict, ticker)
        for date in date_list:
            if the_file_already_exsists(ticker, tickers_token_dict, date):
                print("File already exsists")
                continue
            get_riz_moamelat_namad_zaman(str(date), ticker, tickers_token_dict)

def create_url_and_header_current(ticker_token):
    adress = 'https://cdn.tsetmc.com/api/Trade/GetTrade/' + ticker_token
    header = {'User-Agent' : 'Mozilla/5.0 (Windows NT 10.0; Win64; x64) AppleWebKit/537.36 (KHTML, like Gecko) Chrome/124.0.0.0 Safari/537.36'}

    return adress , header

def create_output_current(final_df, tickers_token_dict, ticker_code):
    top_folder_name = 'current_data'
    outname = tickers_token_dict[ticker_code] +'.csv'
    outdir = tickers_token_dict[ticker_code]

    if not os.path.exists(top_folder_name):
        os.mkdir(top_folder_name)

    if not os.path.exists(top_folder_name + '/'+ outdir):
        os.mkdir(top_folder_name + '/'+ outdir)
        
    final_df.to_csv(f"{top_folder_name}/{outdir}/{outname}",index=False)

def get_current_riz_moamelat_namad(ticker_code, tickers_token_dict):
    
    adress , header = create_url_and_header_current(ticker_code)

    status, file = get_the_file_and_status(adress, header)
    if status !=0:
        return
    
    final_df = create_dataframe_out_of_file(file)
    
    create_output_current(final_df, tickers_token_dict, ticker_code)

def get_current_data(tickers_token_dict):
   for ticker in tickers_token_dict:
        get_current_riz_moamelat_namad(ticker, tickers_token_dict)
    

tickers_code_dict = {'65883838195688438' : 'khodro', '40505767672724777' : 'ranfor'  }
# tickers_token_dict = read_tokens_file('./ticker_tokens.xlsx')
start_date = date(2017,1,1)
finish_date = date(2025,3,8)

dates = pd.date_range(start_date,finish_date,freq='d').strftime('%Y%m%d').tolist()

get_historical_data(tickers_code_dict, dates)

# get_current_data(tickers_token_dict)