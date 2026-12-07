### demo3: ce que reflog sauve
```
(venv) C:\genielogiciel>git reset --hard HEAD~1
warning: unable to rmdir 'wirewise_tech': Directory not empty
HEAD is now at 818d2a0 premier coup

(venv) C:\genielogiciel>git log --oneline
818d2a0 (HEAD -> main, origin/main, origin/HEAD) premier coup
36cbece Initial commit

(venv) C:\genielogiciel>git reflog
818d2a0 (HEAD -> main, origin/main, origin/HEAD) HEAD@{0}: reset: moving to HEAD~1
8ddeeb2 HEAD@{1}: reset: moving to HEAD
8ddeeb2 HEAD@{2}: commit: revue
818d2a0 (HEAD -> main, origin/main, origin/HEAD) HEAD@{3}: commit: premier coup
36cbece HEAD@{4}: clone: from https://github.com/julienbeling2007-droid/genielogiciel.git
```
`commande`: git reset --hard supprimer un commit , git log voir le journal des commit , git reflog porte de secours des commits supprimés

git reflog enfite garde la trace pendant 90jours donc 60 jours les données sont accessibles et 30jours inaccessibles

## recuperation
```
(venv) C:\genielogiciel>git reset --hard 8ddeeb2
HEAD is now at 8ddeeb2 revue
(venv) C:\genielogiciel>git log --oneline       
8ddeeb2 (HEAD -> main) revue
818d2a0 (origin/main, origin/HEAD) premier coup
36cbece Initial commit
```
si on modifie dans une situation où on ne valide pas alors cela ne sera pas sauvegardé dans le reflog 




