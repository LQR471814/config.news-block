open news_domains.csv
| get domain
| each {|it| [$it $"www.($it)"] }
| flatten
| str join "\n"
| save -f auto_reader_view.txt

open news_domains.csv
| get domain
| str join "\n"
| save -f ublock.txt

open news_domains.csv
| get domain
| each {|it| $"*.($it)" }
| sort
| str join "\n"
| save -f leechblock_ng.txt

open news_domains.csv
| get domain
| each {|it| $"\$discard;site=($it)" }
| sort
| str join "\n"
| save -f no_news.goggle
